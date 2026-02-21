
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "udsc.h"
#include "mock_link.h"
int run_cli(int argc,char** argv){ if(argc<2) return 1; if(strcmp(argv[1],"mock")==0){ void* h=0; mock_open(&h); link_t L={ .send=(int(*)(const uint8_t*,size_t,void*))mock_send, .recv=(int(*)(uint8_t*,size_t,int,void*))mock_recv, .ctx=h};
    const char* cmd=argc>2?argv[2]:""; if(strcmp(cmd,"session")==0){ int s = argc>3?strtoul(argv[3],0,0):2; int r=udsc_session(&L,(uint8_t)s); printf("%d\n",r); return r?1:0; }
    else if(strcmp(cmd,"rdbi")==0 && argc>3){ unsigned did=strtoul(argv[3],0,0); unsigned char buf[64]; int n=udsc_rdbi(&L,(uint16_t)did,buf,sizeof(buf)); if(n<0){ puts("-1"); return 1; } for(int i=0;i<n;i++) printf("%02X",buf[i]); puts(""); return 0; }
    else if(strcmp(cmd,"download")==0){ const char* path= argc>3? argv[3] : "file.bin"; int r=udsc_download(&L,path); printf("%d\n",r); return r?1:0; }
  }
  return 1; }
