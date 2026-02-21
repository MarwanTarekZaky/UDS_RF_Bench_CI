int mock_open(void** ph); int mock_send(void* h,const unsigned char* p,unsigned n); int mock_recv(void* h,unsigned char* p,unsigned m,int timeout_ms); int mock_close(void* h);
