#include <stdio.h>

#include "termmicro.h"

#define TERM_MICRO_BUFFER_SIZE 512U

static term_status_t uart_transmit(uint8_t* data, uint32_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        printf("%c",data[i]);
    }

    return kTermOk;
}

termmicro_t tm_config = {0};

int main(void)
{
    uint8_t termmicro_buffer[TERM_MICRO_BUFFER_SIZE];
    uint8_t buff[512];

    termmicro_init(&tm_config, termmicro_buffer, sizeof(termmicro_buffer), &uart_transmit);
  
    while(1)
    {
        uint8_t eol ='\n';
        if (scanf("%511s", buff) != 1)
        {
            continue;
        }
        for (size_t i = 0; buff[i]!=0; i++)
        {
            termmicro_received(&tm_config, &buff[i],1);
        }
        termmicro_received(&tm_config, &eol,1);
        
        termmicro_task(&tm_config);
    }
}
