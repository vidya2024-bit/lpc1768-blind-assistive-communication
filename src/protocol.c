#include "protocol.h"
static uint8_t two_digits(const char *p, uint8_t *v) {
    if (p[0]<'0'||p[0]>'9'||p[1]<'0'||p[1]>'9') return 0;
    *v=(uint8_t)((p[0]-'0')*10+(p[1]-'0'));
    return (uint8_t)(*v!=0u);
}
parsed_command_t protocol_parse(const char *s) {
    parsed_command_t out={CMD_INVALID,0u};
    uint8_t n=0u;
    while (n<8u && s[n]) ++n;
    if (n==6u&&s[0]=='S'&&s[1]=='T'&&s[2]=='A'&&s[3]=='T'&&s[4]=='U'&&s[5]=='S') {
        out.command=CMD_STATUS; return out;
    }
    if (n==6u&&s[0]=='A'&&s[1]=='C'&&s[2]=='K'&&s[3]==','&&two_digits(&s[4],&out.id)) {
        out.command=CMD_ACK;
    } else if (n==7u&&s[0]=='D'&&s[1]=='O'&&s[2]=='N'&&s[3]=='E'&&s[4]==','&&s[5]>='0'&&s[5]<='9'&&s[6]>='0'&&s[6]<='9') {
        out.id=(uint8_t)((s[5]-'0')*10+(s[6]-'0'));
        if (out.id) out.command=CMD_DONE;
    }
    return out;
}
