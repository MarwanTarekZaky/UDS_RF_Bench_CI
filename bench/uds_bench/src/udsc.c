
#include "udsc.h"
#include <string.h>
static int txrx(link_t* l, const uint8_t* q, size_t n, uint8_t* r, size_t m){ if(l->send(q,n,l->ctx)<0) return -1; int k=l->recv(r,m,1000,l->ctx); return k; }
int udsc_session(link_t* l, uint8_t s){ uint8_t q[2]={0x10,s}; uint8_t r[8]; int k=txrx(l,q,2,r,sizeof(r)); return (k>=2 && r[0]==0x50 && r[1]==s)?0:-1; }
int udsc_rdbi(link_t* l, uint16_t did, uint8_t* out, size_t m){ uint8_t q[3]={0x22,(uint8_t)(did>>8),(uint8_t)did}; uint8_t r[64]; int k=txrx(l,q,3,r,sizeof(r)); if(k<3||r[0]!=0x62||r[1]!=q[1]||r[2]!=q[2]) return -1; int n=k-3; if((size_t)n>m) n=(int)m; memcpy(out,&r[3],n); return n; }
int udsc_download(link_t* l, const char* path){ (void)path; uint8_t q[6]={0x34,0x00,0,0,0,16}; uint8_t r[8]; int k=txrx(l,q,6,r,sizeof(r)); return (k>=2 && r[0]==0x74)?0:-1; }
