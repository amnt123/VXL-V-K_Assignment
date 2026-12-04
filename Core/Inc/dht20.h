#ifndef CO3009_DHT20_H
#define CO3009_DHT20_H

#include <stdbool.h>
#include <stdint.h>
#define DHT20_ADDRESS 0x38u
typedef struct { int16_t temperature10; uint16_t humidity10; bool valid; } Reading;
void dht20_init(void);
void dht20_service(void);
Reading dht20_latest(void);
bool dht20_decode(const uint8_t frame[7], Reading *result);

#endif
