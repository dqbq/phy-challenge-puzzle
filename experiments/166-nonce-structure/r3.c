/* Experiment #5 R3: CRT residues. Spec frozen in reports/r3-crt.md.
 * 36 variants, generalised CRT, range+consistency observables,
 * oracle check as k (x mod n == r) and as d (dG == Q).
 * Candidate scalar never printed. Link: -lcrypto -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>

#define MAXSEQ 10
typedef struct { uint32_t cp[MAXSEQ]; int n; } Seq;
typedef struct { int index; char arm; Seq seq; } Tile;
typedef struct { Seq seq; } Entry;
static Tile tiles[256];
static Entry fq[8192];
static int nfq;

static Seq strip_fe0f(Seq s){ Seq o; o.n=0;
    for(int i=0;i<s.n;i++) if(s.cp[i]!=0xFE0F) o.cp[o.n++]=s.cp[i]; return o; }
static int seq_eq(Seq a, Seq b){ if(a.n!=b.n) return 0;
    for(int i=0;i<a.n;i++) if(a.cp[i]!=b.cp[i]) return 0; return 1; }
static Seq parse_hex_seq(const char *s){ Seq o; o.n=0; char buf[256];
    snprintf(buf,sizeof buf,"%s",s); char *save=NULL;
    for(char *t=strtok_r(buf," ",&save); t&&o.n<MAXSEQ;
        t=strtok_r(NULL," ",&save)) o.cp[o.n++]=(uint32_t)strtoul(t,NULL,16);
    return o; }
static const struct { int pos; const char *cps; } DIFFS[] = {
    {9,"1F9D1 1F3FC 200D 1F430 200D 1F9D1 1F3FE"},
    {30,"26F9 1F3FB FE0F 200D 2640 FE0F"},
    {52,"1F468 1F3FF 200D 1F430 200D 1F468 1F3FE"},
    {78,"26F9 1F3FC FE0F"}, {171,"2639"}, {187,"1F574 1F3FE"},
    {243,"1F441"}, {244,"1F469 1F3FC 200D 1F430 200D 1F469 1F3FD"},
    {251,"1F977"}, {255,"1F468 1F3FE 200D 1F527"},
};
static int load_transcription(const char *path){
    FILE *f=fopen(path,"r"); if(!f) return 0;
    char line[1024]; if(!fgets(line,sizeof line,f)){fclose(f);return 0;}
    int n=0;
    while(fgets(line,sizeof line,f)&&n<256){
        if(line[0]=='\n'||!line[0]) continue;
        Tile *t=&tiles[n]; char *p=line;
        t->index=(int)strtol(p,&p,10); p++;
        t->arm=*p; p+=2;
        char *comma=strchr(p,','); if(!comma) break; p=comma+1;
        char cps[256]; comma=strchr(p,','); if(!comma) break;
        snprintf(cps,sizeof cps,"%.*s",(int)(comma-p),p);
        t->seq=parse_hex_seq(cps); n++;
    }
    fclose(f);
    for(size_t d=0;d<sizeof DIFFS/sizeof DIFFS[0];d++)
        tiles[DIFFS[d].pos-1].seq=parse_hex_seq(DIFFS[d].cps);
    tiles[251-1].seq=parse_hex_seq("1F977 1F3FC");
    return n==256;
}
static int copy_group(char *dst,size_t dst_size,const char *src){
    size_t len=strlen(src);
    while(len>0&&(src[len-1]=='\n'||src[len-1]=='\r'||src[len-1]==' ')) len--;
    while(*src==' '){src++;len--;}
    if(len==0||len>=dst_size) return -1;
    memcpy(dst,src,len); dst[len]='\0'; return 0;
}
static int load_fq(const char *path){
    FILE *f=fopen(path,"r"); if(!f) return 0;
    char line[2048], group[64]="";
    nfq=0;
    while(fgets(line,sizeof line,f)){
        if(strncmp(line,"# group:",8)==0){
            if(copy_group(group,sizeof group,line+9)!=0){
                fprintf(stderr,"invalid/oversized group name\n");
                fclose(f); return 0;
            }
            continue;
        }
        if(line[0]=='#'||!strchr(line,';')) continue;
        if(!strstr(line,"; fully-qualified")) continue;
        char *semi=strchr(line,';');
        char code[256];
        snprintf(code,sizeof code,"%.*s",(int)(semi-line),line);
        for(int i=(int)strlen(code)-1;i>=0&&code[i]==' ';i--) code[i]=0;
        fq[nfq].seq=parse_hex_seq(code); nfq++;
        if(nfq>=8192) break;
    }
    fclose(f); return nfq;
}
static int idx_of(Seq s){ Seq n=strip_fe0f(s);
    for(int i=0;i<nfq;i++) if(seq_eq(strip_fe0f(fq[i].seq),n)) return i;
    return -1; }

/* oracle V2 logic */
static const char *TARGET_PUBKEY_HEX=
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *SIG_R_HEX=
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static EC_GROUP *group; static BN_CTX *ctx;
static int check_bn(const BIGNUM *scalar,int as_k){
    const BIGNUM *n=EC_GROUP_get0_order(group);
    if(!scalar||BN_is_zero(scalar)||BN_is_negative(scalar)||
       BN_cmp(scalar,n)>=0) return 0;
    EC_POINT *pt=EC_POINT_new(group); int hit=0;
    if(pt&&EC_POINT_mul(group,pt,scalar,NULL,NULL,ctx)){
        if(as_k){
            BIGNUM *x=BN_new(),*r=NULL;
            if(x&&BN_hex2bn(&r,SIG_R_HEX)&&
               EC_POINT_get_affine_coordinates(group,pt,x,NULL,ctx)&&
               BN_nnmod(x,x,n,ctx))
                hit=BN_cmp(x,r)==0;
            BN_free(x); BN_free(r);
        }else{
            unsigned char buf[33];
            size_t m=EC_POINT_point2oct(group,pt,
                POINT_CONVERSION_COMPRESSED,buf,sizeof buf,ctx);
            if(m==33){ char hex[67];
                for(int i=0;i<33;i++) sprintf(hex+2*i,"%02x",buf[i]);
                hit=strcmp(hex,TARGET_PUBKEY_HEX)==0; }
        }
    }
    EC_POINT_free(pt); return hit;
}

/* generalised CRT: x (mod M) combined with a (mod m).
 * Returns 1 consistent (x,M updated), 0 inconsistent. */
static int crt_combine(BIGNUM *x,BIGNUM *M,long a,long m){
    BIGNUM *bm=BN_new(),*ba=BN_new(),*g=BN_new(),*diff=BN_new(),
           *Mg=BN_new(),*mg=BN_new(),*inv=NULL,*t=BN_new(),*tmp=BN_new();
    int ok=0;
    if(!bm||!ba||!g||!diff||!Mg||!mg||!t||!tmp) goto done;
    BN_set_word(bm,(BN_ULONG)m);
    BN_set_word(ba,(BN_ULONG)((a%m+m)%m));
    if(!BN_gcd(g,M,bm,ctx)) goto done;
    if(!BN_sub(diff,ba,x)) goto done;
    if(!BN_nnmod(tmp,diff,g,ctx)||!BN_is_zero(tmp)) goto done; /* inconsistent */
    if(!BN_div(Mg,NULL,M,g,ctx)||!BN_div(mg,NULL,bm,g,ctx)) goto done;
    if(!BN_div(diff,NULL,diff,g,ctx)) goto done;
    inv=BN_mod_inverse(NULL,Mg,mg,ctx);
    if(!inv) goto done;
    if(!BN_mod_mul(t,diff,inv,mg,ctx)) goto done;
    if(!BN_mul(tmp,M,t,ctx)||!BN_add(x,x,tmp)) goto done;
    if(!BN_mul(M,Mg,bm,ctx)) goto done;               /* M = lcm */
    if(!BN_nnmod(x,x,M,ctx)) goto done;
    ok=1;
done:
    BN_free(bm);BN_free(ba);BN_free(g);BN_free(diff);BN_free(Mg);
    BN_free(mg);BN_free(inv);BN_free(t);BN_free(tmp);
    return ok;
}

static int primes[256];
static void gen_primes(void){ int c=0;
    for(int v=2;c<256;v++){ int p=1;
        for(int d=2;d*d<=v;d++) if(v%d==0){p=0;break;}
        if(p) primes[c++]=v; } }

typedef struct { int inner, outer, k; } Pair;
static int hits_total, variants_total;

static void run_variant(const char *label,const long *a,const long *m,int cnt){
    variants_total++;
    const BIGNUM *n=EC_GROUP_get0_order(group);
    BIGNUM *x=BN_new(),*M=BN_new();
    BN_zero(x); BN_one(M);
    int t=0, incons=0;
    while(t<cnt&&BN_cmp(M,n)<=0){
        if(!crt_combine(x,M,a[t],m[t])) incons++;
        t++;
    }
    int range_ok=BN_cmp(x,n)<0&&!BN_is_zero(x);
    int matches=0; double expected=0;
    for(int i=t;i<cnt;i++){
        expected+=1.0/(double)m[i];
        long r=(long)BN_mod_word(x,(BN_ULONG)m[i]);
        long want=((a[i]%m[i])+m[i])%m[i];
        if(r==want) matches++;
    }
    /* continue combining all for inconsistency count */
    BIGNUM *x2=BN_dup(x),*M2=BN_dup(M);
    for(int i=t;i<cnt;i++) if(!crt_combine(x2,M2,a[i],m[i])) incons++;
    BN_free(x2); BN_free(M2);
    int hk=0,hd=0;
    if(range_ok){ hk=check_bn(x,1); hd=check_bn(x,0); }
    if(hk||hd){ hits_total++;
        printf("HIT %s as-%s\n",label,hk?"k":"d"); }
    printf("{\"variant\":\"%s\",\"t_used\":%d,\"range_ok\":%d,"
           "\"matches\":%d,\"remaining\":%d,\"expected\":%.3f,"
           "\"inconsistencies\":%d,\"hit_k\":%d,\"hit_d\":%d}\n",
           label,t,range_ok,matches,cnt-t,expected,incons,hk,hd);
    BN_clear_free(x); BN_free(M);
}

int main(int argc,char **argv){
    group=EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx=BN_CTX_new();
    if(!group||!ctx){fprintf(stderr,"init failed\n");return 2;}
    const char *trans=NULL,*fqpath=NULL;
    for(int i=1;i<argc;i++){
        if(strncmp(argv[i],"17.0=",5)==0) fqpath=argv[i]+5;
        else if(strstr(argv[i],".csv")) trans=argv[i];
        else if(!fqpath) fqpath=argv[i];
    }
    if(!trans||!fqpath||!load_transcription(trans)||!load_fq(fqpath)){
        fprintf(stderr,"load failed\n"); return 2; }
    gen_primes();

    /* synthetic positive control */
    {
        long a[124],m[124];
        for(int i=0;i<124;i++){ m[i]=primes[i]; a[i]=0x12345L%primes[i]; }
        const BIGNUM *n=EC_GROUP_get0_order(group);
        BIGNUM *x=BN_new(),*M=BN_new(); BN_zero(x); BN_one(M);
        int t=0; while(t<124&&BN_cmp(M,n)<=0){ crt_combine(x,M,a[t],m[t]); t++; }
        int rec=BN_is_word(x,0x12345);
        int matches=0;
        for(int i=t;i<124;i++)
            if((long)BN_mod_word(x,(BN_ULONG)m[i])==a[i]) matches++;
        printf("{\"control\":\"synthetic\",\"recovered\":%d,"
               "\"matches\":%d,\"remaining\":%d}\n",rec,matches,124-t);
        BN_free(x); BN_free(M);
        if(!rec){ printf("R3 CONTROL FAIL\n"); return 1; }
    }

    for(int pos189=0;pos189<2;pos189++){
        tiles[189-1].seq=parse_hex_seq(pos189?"2764 FE0F":"1FA77");
        int arm_idx[2][128], arm_n[2]={0,0};
        for(int i=0;i<256;i++){
            int arm=tiles[i].arm=='A'?0:1;
            if(arm_n[arm]<128) arm_idx[arm][arm_n[arm]++]=idx_of(tiles[i].seq);
        }
        Pair pairs[2][64]; int npair[2]={0,0};
        for(int arm=0;arm<2;arm++)
            for(int k=0;k<64;k++){
                int inner=arm_idx[arm][k], outer=arm_idx[arm][127-k];
                if(inner<0||outer<0||inner>=2048||outer>=2048) continue;
                pairs[arm][npair[arm]].inner=inner;
                pairs[arm][npair[arm]].outer=outer;
                pairs[arm][npair[arm]].k=k;
                npair[arm]++;
            }
        int total=npair[0]+npair[1];
        printf("{\"pos189\":\"%s\",\"regular_pairs\":%d}\n",
               pos189?"red":"pink",total);
        if(total!=124) continue;
        for(int order=0;order<2;order++){
            Pair seq[124]; int c=0;
            if(order==0){ for(int arm=0;arm<2;arm++)
                for(int i=0;i<npair[arm];i++) seq[c++]=pairs[arm][i]; }
            else{ for(int k=0;k<64;k++)
                for(int arm=0;arm<2;arm++)
                    for(int i=0;i<npair[arm];i++)
                        if(pairs[arm][i].k==k) seq[c++]=pairs[arm][i]; }
            const char *rnames[4]={"inner","outer","min","max"};
            for(int r=0;r<4;r++){
                long a[124],mp[124],mq[124];
                for(int i=0;i<124;i++){
                    int in=seq[i].inner,out=seq[i].outer;
                    int res=r==0?in:r==1?out:r==2?(in<out?in:out):(in>out?in:out);
                    int oth=r==0?out:r==1?in:r==2?(in>out?in:out):(in<out?in:out);
                    a[i]=res; mp[i]=primes[i]; mq[i]=oth;
                }
                char label[96];
                snprintf(label,sizeof label,"%s-%s-P-%s",
                         pos189?"red":"pink",rnames[r],
                         order?"kmajor":"armmajor");
                run_variant(label,a,mp,124);
                snprintf(label,sizeof label,"%s-%s-Q-%s",
                         pos189?"red":"pink",rnames[r],
                         order?"kmajor":"armmajor");
                run_variant(label,a,mq,124);
                if(r==0&&pos189==0&&order==0){
                    /* negative controls on this variant */
                    long as[124]; memcpy(as,a,sizeof as);
                    uint64_t s=1;
                    for(int i=123;i>0;i--){ s=s*6364136223846793005ULL+1;
                        int j=(int)((s>>33)%(uint64_t)(i+1));
                        long tmp=as[i]; as[i]=as[j]; as[j]=tmp; }
                    run_variant("control-shuffled",as,mp,124);
                    long ap[124]; memcpy(ap,a,sizeof ap); ap[0]+=1;
                    run_variant("control-perturbed",ap,mp,124);
                }
            }
            /* S family: a_i = position, m_i = inner idx */
            long a[124],m[124];
            for(int i=0;i<124;i++){ a[i]=i; m[i]=seq[i].inner; }
            char label[96];
            snprintf(label,sizeof label,"%s-S-%s",
                     pos189?"red":"pink",order?"kmajor":"armmajor");
            run_variant(label,a,m,124);
        }
    }
    printf("R3 variants=%d hits=%d verdict=%s\n",variants_total,
           hits_total,hits_total?"HIT":"MISS");
    return 0; /* MISS is a result, not CI failure */
}
