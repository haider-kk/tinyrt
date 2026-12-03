#ifndef CONFIG_H
#define CONFIG_H

/* System-wide limits */
#define BATTERY_LOW_PCT    (20)
#define MOTOR_TEMP_MAX_C   (95)
#define MAX_PAYLOAD_KG     (250)

/* Task periods (in milliseconds) */
#define PERIOD_SENSOR_MS   (10U)
#define PERIOD_MONITOR_MS  (20U)
#define PERIOD_FSM_MS      (50U)
#define PERIOD_WD_MS       (100U)
#define PERIOD_LOG_MS      (500U)

/* Task priorities (higher number = higher priority) */
#define PRIO_SENSOR        (5U)
#define PRIO_MONITOR       (4U)
#define PRIO_FSM           (3U)
#define PRIO_WD            (2U)
#define PRIO_LOG           (1U)

/* Watchdog timeouts (in milliseconds) */
#define WD_TIMEOUT_SENSOR  (30U)
#define WD_TIMEOUT_MONITOR (60U)
#define WD_TIMEOUT_FSM     (150U)
#define WD_TIMEOUT_WD      (300U)

#endif