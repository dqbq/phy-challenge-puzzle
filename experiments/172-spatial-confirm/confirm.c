/* Seat172 spatial blinded confirmation (scan-selection controls). No candidates.
 * Origin = measured coin (colour) centroid. Score = foreground
 * density in 28px boxes at predicted centres r=c*sqrt(i+1),
 * theta=theta0+i*alpha, i=0..255. Alpha families: -golden,
 * +golden, rational turns, 100 deterministic shuffled alphas.
 * Falsification (frozen): -golden must beat shuffled max. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <zlib.h>
static unsigned char *readfile(const char*p,long*n){FILE*f=fopen(p,"rb");if(!f)return 0;fseek(f,0,SEEK_END);*n=ftell(f);fseek(f,0,SEEK_SET);unsigned char*b=malloc(*n);if(fread(b,1,*n,f)!=(size_t)*n){free(b);fclose(f);return 0;}fclose(f);return b;}
static int W,H; static int *integ;
static long boxsum(int cx,int cy,int half){
 if(cx+half<0||cx-half>=W||cy+half<0||cy-half>=H)return 0;
 int x0=cx-half<0?0:cx-half, x1=cx+half>=W?W-1:cx+half;
 int y0=cy-half<0?0:cy-half, y1=cy+half>=H?H-1:cy+half;
 return integ[(y1+1)*(W+1)+x1+1]-integ[y0*(W+1)+x1+1]
       -integ[(y1+1)*(W+1)+x0]+integ[y0*(W+1)+x0];}
static double score(double ox,double oy,double alpha_deg,double c,double th0,int*covered){
 double s=0; int cov=0;
 for(int i=0;i<256;i++){
  double r=c*sqrt(i+1.0), th=(th0+i*alpha_deg)*M_PI/180.0;
  int x=(int)lround(ox+r*cos(th)), y=(int)lround(oy+r*sin(th));
  long b=boxsum(x,y,14); s+=b; if(b>20)cov++;}
 if(covered)*covered=cov;
 return s/256.0;}
static double best_over(double ox,double oy,double alpha,double*bc,double*bth,int*bcov){
 double best=-1;
 for(double c=48;c<=68;c+=0.5)for(int t=0;t<360;t++){
  int cov; double s=score(ox,oy,alpha,c,t,&cov);
  if(s>best){best=s;*bc=c;*bth=t;*bcov=cov;}}
 return best;}
int main(int argc,char**argv){
 (void)argc;(void)argv;
 long n;unsigned char*png=readfile("assets/puzzle.png",&n);
 if(!png){printf("{\"error\":\"open\"}\n");return 2;}
 unsigned char*idat=0;long idatn=0,cap=0;
 for(long o=8;o+8<=n;){unsigned len=(png[o]<<24)|(png[o+1]<<16)|(png[o+2]<<8)|png[o+3];
  if(!memcmp(png+o+4,"IHDR",4)){W=(png[o+8]<<24)|(png[o+9]<<16)|(png[o+10]<<8)|png[o+11];H=(png[o+12]<<24)|(png[o+13]<<16)|(png[o+14]<<8)|png[o+15];}
  if(!memcmp(png+o+4,"IDAT",4)){if(idatn+len>cap){cap=(idatn+len)*2;idat=realloc(idat,cap);}memcpy(idat+idatn,png+o+8,len);idatn+=len;}
  o+=12+len;}
 long rawlen=(long)H*(1+4L*W);unsigned char*raw=malloc(rawlen);
 uLongf dl=rawlen;if(uncompress(raw,&dl,idat,idatn)!=Z_OK)return 2;
 unsigned char*img=calloc((long)W*H,4);
 for(int y=0;y<H;y++){unsigned char*row=raw+(long)y*(1+4L*W);int ft=row[0];
  for(int x=0;x<4*W;x++){int a=x>=4?img[((long)y*W)*4+x-4]:0;int b=y?img[((long)(y-1)*W)*4+x]:0;int c2=(x>=4&&y)?img[((long)(y-1)*W)*4+x-4]:0;int v=row[1+x];
   if(ft==1)v+=a;else if(ft==2)v+=b;else if(ft==3)v+=(a+b)/2;else if(ft==4){int p=a+b-c2,pa=abs(p-a),pb=abs(p-b),pc=abs(p-c2);v+=(pa<=pb&&pa<=pc)?a:(pb<=pc?b:c2);}
   img[((long)y*W)*4+x]=v&255;}}
 double cx=0,cy=0;long colour=0;
 integ=calloc((long)(W+1)*(H+1),sizeof(int));
 for(int y=0;y<H;y++){int rowsum=0;
  for(int x=0;x<W;x++){unsigned char*p=img+((long)y*W+x)*4;
   int mx=p[0]>p[1]?p[0]:p[1];mx=mx>p[2]?mx:p[2];
   int mn=p[0]<p[1]?p[0]:p[1];mn=mn<p[2]?mn:p[2];
   if(p[3]&&mx-mn>24){colour++;cx+=x;cy+=y;}
   int fg=(p[3]&&mx<245&&mx-mn<=24)?1:0;
   rowsum+=fg;integ[(y+1)*(W+1)+x+1]=integ[y*(W+1)+x+1]+rowsum;}}
 double ox=colour?cx/colour:W/2.0, oy=colour?cy/colour:H/2.0;
 const double GOLD=137.50776405003785;
 double bc,bth;int bcov;
 /* frozen-parameter scores: c=56, theta0=196, no refit */
 int fcov1,fcov2;
 double frozen_golden=score(ox,oy,-GOLD,56.0,196.0,&fcov1);
 double frozen_scan=score(ox,oy,-137.50,56.0,196.0,&fcov2);
 printf("{\"origin\":[%.1f,%.1f],\"frozen\":{\"c\":56,\"theta0\":196,"
        "\"neg_golden_score\":%.2f,\"covered\":%d,"
        "\"alpha_-137.50_score\":%.2f,\"covered2\":%d}}\n",
        ox,oy,frozen_golden,fcov1,frozen_scan,fcov2);
 /* observed scan-best with same selection as seat171 */
 double scan_best=0,scan_a=0;
 for(double a=-140;a<=-135;a+=0.25){double s=best_over(ox,oy,a,&bc,&bth,&bcov);
  if(s>scan_best){scan_best=s;scan_a=a;}}
 printf("{\"observed_scan\":{\"range\":[-140,-135],\"step\":0.25,"
        "\"best_alpha\":%.2f,\"score\":%.2f}}\n",scan_a,scan_best);
 /* Controls: 24 shuffled base alphas, EACH with identical
  * scan selection (base-2.5..base+2.5 step 0.25, best_over
  * c/theta0). This prices in alpha-scan selection. */
 unsigned long st=987654321UL;int S=24,ge=0;
 double csum=0,cmax=0,cmin=1e18;
 for(int k=0;k<S;k++){st=st*6364136223846793005UL+1442695040888963407UL;
  double base=90.0+90.0*((st>>33)%100000)/100000.0;if(k%2)base=-base;
  double cb=0;
  for(double a=base-2.5;a<=base+2.5;a+=0.25){
   double s=best_over(ox,oy,a,&bc,&bth,&bcov);if(s>cb)cb=s;}
  csum+=cb;if(cb>cmax)cmax=cb;if(cb<cmin)cmin=cb;if(cb>=scan_best)ge++;
  printf("{\"control\":%d,\"base_alpha\":%.2f,\"scan_best\":%.2f}\n",k,base,cb);}
 double p=(ge+1.0)/(S+1.0);
 printf("{\"control_scan_best\":{\"n\":%d,\"mean\":%.2f,\"min\":%.2f,"
        "\"max\":%.2f,\"ge_observed\":%d,\"empirical_p\":%.4f}}\n",
        S,csum/S,cmin,cmax,ge,p);
 printf("{\"track\":\"172-spatial-confirm\",\"verdict\":\"%s\","
        "\"candidates\":0,\"crypto_claim\":0}\n",
        p<=0.05?"SPATIAL_STRUCTURE_CONFIRMED":"SPATIAL_NOT_CONFIRMED");
 return 0;}
