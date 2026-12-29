/* Seat169 Track A: visual census only, no candidates.
 * PNG decode via zlib (seat163 pattern), defaults assets/puzzle.png.
 * Measures colour-pixel bbox/centroid (coin), alpha, quadrant density. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
static unsigned char *readfile(const char*p,long*n){FILE*f=fopen(p,"rb");if(!f)return 0;fseek(f,0,SEEK_END);*n=ftell(f);fseek(f,0,SEEK_SET);unsigned char*b=malloc(*n);if(fread(b,1,*n,f)!=(size_t)*n){free(b);fclose(f);return 0;}fclose(f);return b;}
int main(int argc,char**argv){
 const char*path="assets/puzzle.png";(void)argc;(void)argv;
 long n;unsigned char*png=readfile(path,&n);if(!png){printf("{\"error\":\"open\"}\n");return 2;}
 int W=0,H=0;unsigned char*idat=0;long idatn=0,idatcap=0;
 for(long o=8;o+8<=n;){unsigned len=(png[o]<<24)|(png[o+1]<<16)|(png[o+2]<<8)|png[o+3];
  if(!memcmp(png+o+4,"IHDR",4)){W=(png[o+8]<<24)|(png[o+9]<<16)|(png[o+10]<<8)|png[o+11];H=(png[o+12]<<24)|(png[o+13]<<16)|(png[o+14]<<8)|png[o+15];}
  if(!memcmp(png+o+4,"IDAT",4)){if(idatn+len>idatcap){idatcap=(idatn+len)*2;idat=realloc(idat,idatcap);}memcpy(idat+idatn,png+o+8,len);idatn+=len;}
  o+=12+len;}
 long rawlen=(long)H*(1+4L*W);unsigned char*raw=malloc(rawlen);
 uLongf dl=rawlen;if(uncompress(raw,&dl,idat,idatn)!=Z_OK){printf("{\"error\":\"inflate\"}\n");return 2;}
 unsigned char*img=calloc((long)W*H,4);
 for(int y=0;y<H;y++){unsigned char*row=raw+(long)y*(1+4L*W);int ft=row[0];
  for(int x=0;x<4*W;x++){int a=x>=4?img[((long)y*W)*4+x-4]:0;int b=y?img[((long)(y-1)*W)*4+x]:0;int c=(x>=4&&y)?img[((long)(y-1)*W)*4+x-4]:0;int v=row[1+x];
   if(ft==1)v+=a;else if(ft==2)v+=b;else if(ft==3)v+=(a+b)/2;else if(ft==4){int p=a+b-c,pa=abs(p-a),pb=abs(p-b),pc=abs(p-c);v+=(pa<=pb&&pa<=pc)?a:(pb<=pc?b:c);}
   img[((long)y*W)*4+x]=v&255;}}
 long colour=0,grey=0,alpha0=0,quad[4]={0,0,0,0};double cx=0,cy=0;int minx=W,miny=H,maxx=0,maxy=0;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){unsigned char*p=img+((long)y*W+x)*4;
  if(p[3]==0){alpha0++;continue;}
  int mx=p[0]>p[1]?p[0]:p[1];mx=mx>p[2]?mx:p[2];int mn=p[0]<p[1]?p[0]:p[1];mn=mn<p[2]?mn:p[2];
  if(mx-mn>24){colour++;cx+=x;cy+=y;if(x<minx)minx=x;if(x>maxx)maxx=x;if(y<miny)miny=y;if(y>maxy)maxy=y;}
  else grey++;
  if(mx<245)quad[(y>=H/2)*2+(x>=W/2)]++;}
 printf("{\"track\":\"169-A\",\"w\":%d,\"h\":%d,\"colour_px\":%ld,\"grey_px\":%ld,\"alpha0_px\":%ld,"
        "\"colour_bbox\":[%d,%d,%d,%d],\"colour_centroid\":[%.1f,%.1f],"
        "\"dark_quad\":[%ld,%ld,%ld,%ld],\"candidates\":0}\n",
        W,H,colour,grey,alpha0,minx,miny,maxx,maxy,colour?cx/colour:0,colour?cy/colour:0,
        quad[0],quad[1],quad[2],quad[3]);
 return 0;}
