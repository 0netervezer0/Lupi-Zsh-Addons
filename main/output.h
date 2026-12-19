#ifndef OUTPUT_H
#define OUTPUT_H

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define RESET   "\033[0m"

#define FLAG_ERR   RED "[X]" RESET
#define FLAG_WARN  YELLOW "[!]" RESET
#define FLAG_INFO  BLUE "[?]" RESET
#define FLAG_OK    GREEN "[✓]" RESET

#endif
