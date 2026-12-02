#include <stddef.h>
#include "logger.h"
#include "platform.h"

void log_init(logger_t *log)
{
    if (log != NULL)
    {
        uint32_t i;

        for (i = 0U; i < LOG_CAPACITY; i++)
        {
            log->entries[i].tick = 0U;
            log->entries[i].code = 0U;
            log->entries[i].severity = LOG_INFO;
        }
        log->head = 0U;
        log->total = 0U;
    }
}

void log_event(logger_t *log, log_severity_t severity, uint16_t code, uint32_t tick)
{
    if (log != NULL)
    {
        log->entries[log->head].tick = tick;
        log->entries[log->head].code = code;
        log->entries[log->head].severity = severity;

        log->head = (log->head + 1U) % LOG_CAPACITY;
        log->total = log->total + 1U;
    }
}

uint32_t log_count(const logger_t *log)
{
    uint32_t count = 0U;

    if (log != NULL)
    {
        if (log->total < LOG_CAPACITY)
        {
            count = log->total;
        }
        else
        {
            count = LOG_CAPACITY;
        }
    }
    return count;
}

void log_dump(const logger_t *log)
{
    if (log != NULL)
    {
        uint32_t count = log_count(log);
        uint32_t start;
        uint32_t i;
        char buf[64];

        if (log->total < LOG_CAPACITY)
        {
            start = 0U;
        }
        else
        {
            start = log->head;   /* oldest entry is at head when wrapped */
        }

        for (i = 0U; i < count; i++)
        {
            uint32_t idx = (start + i) % LOG_CAPACITY;
            uint32_t tick = log->entries[idx].tick;
            uint16_t code = log->entries[idx].code;
            log_severity_t sev = log->entries[idx].severity;
            const char *sev_str;
            uint32_t p;
            uint32_t v;
            uint32_t digits;
            uint32_t divisor;

            if (sev == LOG_ERROR)
            {
                sev_str = "ERR";
            }
            else if (sev == LOG_WARN)
            {
                sev_str = "WRN";
            }
            else
            {
                sev_str = "INF";
            }

            /* Manually build the log line into buf (no snprintf — MISRA 21.6 spirit) */
            p = 0U;

            /* "[LOG] " */
            buf[p] = '['; p = p + 1U;
            buf[p] = 'L'; p = p + 1U;
            buf[p] = 'O'; p = p + 1U;
            buf[p] = 'G'; p = p + 1U;
            buf[p] = ']'; p = p + 1U;
            buf[p] = ' '; p = p + 1U;

            /* severity (3 chars) */
            buf[p] = sev_str[0]; p = p + 1U;
            buf[p] = sev_str[1]; p = p + 1U;
            buf[p] = sev_str[2]; p = p + 1U;
            buf[p] = ' '; p = p + 1U;

            /* "tick=" */
            buf[p] = 't'; p = p + 1U;
            buf[p] = 'i'; p = p + 1U;
            buf[p] = 'c'; p = p + 1U;
            buf[p] = 'k'; p = p + 1U;
            buf[p] = '='; p = p + 1U;

            /* tick value (unsigned decimal) */
            v = tick;
            digits = 1U;
            divisor = 1U;
            while ((v / 10U) > 0U)
            {
                v = v / 10U;
                digits = digits + 1U;
                divisor = divisor * 10U;
            }
            v = tick;
            while (digits > 0U)
            {
                buf[p] = (char)('0' + (v / divisor));
                v = v % divisor;
                divisor = divisor / 10U;
                p = p + 1U;
                digits = digits - 1U;
            }

            /* " code=" */
            buf[p] = ' '; p = p + 1U;
            buf[p] = 'c'; p = p + 1U;
            buf[p] = 'o'; p = p + 1U;
            buf[p] = 'd'; p = p + 1U;
            buf[p] = 'e'; p = p + 1U;
            buf[p] = '='; p = p + 1U;

            /* code value (unsigned decimal) */
            v = (uint32_t)code;
            digits = 1U;
            divisor = 1U;
            while ((v / 10U) > 0U)
            {
                v = v / 10U;
                digits = digits + 1U;
                divisor = divisor * 10U;
            }
            v = (uint32_t)code;
            while (digits > 0U)
            {
                buf[p] = (char)('0' + (v / divisor));
                v = v % divisor;
                divisor = divisor / 10U;
                p = p + 1U;
                digits = digits - 1U;
            }

            /* newline and null terminator */
            buf[p] = '\n'; p = p + 1U;
            buf[p] = '\0';

            plat_write(buf);
        }
    }
}
