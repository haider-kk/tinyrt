#ifndef LOGGER_H
#define LOGGER_H

#include <stdint.h>

#define LOG_CAPACITY (32U)

typedef enum
{
    LOG_INFO = 0,
    LOG_WARN,
    LOG_ERROR
} log_severity_t;

typedef struct
{
    uint32_t       tick;
    uint16_t       code;
    log_severity_t severity;
} log_entry_t;

typedef struct
{
    log_entry_t entries[LOG_CAPACITY];
    uint32_t    head;   /* next write index */
    uint32_t    total;  /* total entries ever written */
} logger_t;

void        log_init(logger_t *log);
void        log_event(logger_t *log, log_severity_t severity, uint16_t code, uint32_t tick);
uint32_t    log_count(const logger_t *log);
void        log_dump(const logger_t *log);

#endif