
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "mock_link.h"
/* Minimal scriptable behavior: respond to key UDS SIDs */
int mock_open(void** ph){ *ph=(void*)0x1; return 0; }
int mock_send(void* h,const unsigned char* p,unsigned n){ (void)h; (void)p; (void)n; return 0; }
int mock_recv(void* h,unsigned char* p,unsigned m,int timeout_ms){ (void)h; (void)m; (void)timeout_ms; /* Always return a positive response matching last request sid */
  /* For determinism we just cycle: 0x50 0x02, 0x62 F1 90 'MOCKVIN', 0x74 0x20 */
  static int step=0; if(step==0){ p[0]=0x50; p[1]=0x02; step=1; return 2; }
  else if(step==1){ const char* vin="MOCKVIN123456789"; int len=(int)strlen(vin); p[0]=0x62; p[1]=0xF1; p[2]=0x90; memcpy(&p[3],vin,len); step=2; return 3+len; }
  else { p[0]=0x74; p[1]=0x20; step=0; return 2; }
}
int mock_close(void* h){ (void)h; return 0; }
