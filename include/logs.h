#ifndef _EEEM_LOGS_H_
#define _EEEM_LOGS_H_

enum LogLevel {
    Info,
    Warn,
    Error,
    Fatal
};

void log_message(char const *const message, enum LogLevel level)
{
    switch (level) {
    case Info:
        fprintf(stderr, "[INFO] %s.\n", message);
        break;
    case Warn:
        fprintf(stderr, "[WARN] %s.\n", message);
        break;
    case Error:
        fprintf(stderr, "[ERROR] %s.\n", message);
        break;
    case Fatal:
        fprintf(stderr, "[FATAL] %s.\n", message);
        break;
    default:
        fprintf(stderr, "[FATAL] Unknown log level. Yeet yourself from a bridge.\n");
        log_message(message, Info);
    }
}

void dump_array(uint64_t* array, size_t array_length) {
    for (int i = 0; i < array_length; i++) {
        fprintf(stderr, "\t%.16lx\n", array[i]);
    }
}

#endif // _EEEM_LOGS_H_
