#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <stdint.h>
typedef enum { CMD_INVALID, CMD_ACK, CMD_DONE, CMD_STATUS } command_t;
typedef struct { command_t command; uint8_t id; } parsed_command_t;
parsed_command_t protocol_parse(const char *line);
#endif
