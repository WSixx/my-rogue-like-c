#ifndef TERMINAL_H
#define TERMINAL_H

[[nodiscard]] bool term_enable_raw(void);
[[nodiscard]] bool term_read_key(char* out_key);

void term_clear(void);

#endif