
#ifndef UDSC_H
#define UDSC_H
#include <stddef.h>
#include <stdint.h>
/* a tiny link that returns canned responses */
typedef struct { int (*send)(const uint8_t* p,size_t n, void* ctx); int (*recv)(uint8_t* p,size_t m, int timeout_ms, void* ctx); void* ctx; } link_t;
int udsc_session(link_t* l, uint8_t session);
int udsc_rdbi(link_t* l, uint16_t did, uint8_t* out, size_t m);
int udsc_download(link_t* l, const char* path);
#endif
