/**
 * Modelo inicial do CS50
 * Pronto a usar em https://www.onlinegdb.com  (selecione a linguagem: C)
 *
 * Basta escrever o seu código dentro de main(). As funções auxiliares do CS50
 * get_int, get_float, get_double, get_char, get_long, get_string
 * estão todas disponíveis sem qualquer configuração adicional.
 *
 * COMO UTILIZAR NO ONLINEGDB:
 *   1. Aceda a https://www.onlinegdb.com
 *   2. Certifique-se de que a linguagem está definida como “C” (menu suspenso no canto superior direito)
 *   3. Cole este ficheiro na íntegra, substituindo o que quer que esteja lá
 *   4. Escreva o seu código dentro de main() abaixo
 *   5. Clique no botão verde “Run”
 */
 
/* ------------------------------------------------------------------ */
/*  Biblioteca CS50 - não altere nada entre estas duas linhas      */
/* ------------------------------------------------------------------ */

#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
typedef char *string;
 
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-security"
 
static size_t _cs50_allocations = 0;
static string *_cs50_strings = NULL;
 
string _cs50_get_string(va_list *args, const char *format, ...)
{
    if (_cs50_allocations == SIZE_MAX / sizeof(string)) return NULL;
    string buffer = NULL;
    size_t capacity = 0, size = 0;
    int c;
    if (format != NULL)
    {
        va_list ap;
        if (args == NULL) va_start(ap, format);
        else va_copy(ap, *args);
        vprintf(format, ap);
        va_end(ap);
    }
    while ((c = fgetc(stdin)) != '\r' && c != '\n' && c != EOF)
    {
        if (size + 1 > capacity)
        {
            if (capacity < SIZE_MAX) capacity++;
            else { free(buffer); return NULL; }
            string temp = realloc(buffer, capacity);
            if (temp == NULL) { free(buffer); return NULL; }
            buffer = temp;
        }
        buffer[size++] = c;
    }
    if (size == 0 && c == EOF) return NULL;
    if (size == SIZE_MAX) { free(buffer); return NULL; }
    if (c == '\r' && (c = fgetc(stdin)) != '\n')
        if (c != EOF && ungetc(c, stdin) == EOF) { free(buffer); return NULL; }
    string s = realloc(buffer, size + 1);
    if (s == NULL) { free(buffer); return NULL; }
    s[size] = '\0';
    string *tmp = realloc(_cs50_strings, sizeof(string) * (_cs50_allocations + 1));
    if (tmp == NULL) { free(s); return NULL; }
    _cs50_strings = tmp;
    _cs50_strings[_cs50_allocations++] = s;
    return s;
}
#define get_string(...) _cs50_get_string(NULL, __VA_ARGS__)
 
char get_char(const char *format, ...)
{
    va_list ap; va_start(ap, format);
    while (true)
    {
        string line = _cs50_get_string(&ap, format);
        if (line == NULL) { va_end(ap); return CHAR_MAX; }
        char c, d;
        if (sscanf(line, "%c%c", &c, &d) == 1) { va_end(ap); return c; }
    }
}
 
double get_double(const char *format, ...)
{
    va_list ap; va_start(ap, format);
    while (true)
    {
        string line = _cs50_get_string(&ap, format);
        if (line == NULL) { va_end(ap); return DBL_MAX; }
        if (strlen(line) > 0 && !isspace((unsigned char)line[0]))
        {
            char *tail; errno = 0;
            double d = strtod(line, &tail);
            if (errno == 0 && *tail == '\0' && isfinite(d) && d < DBL_MAX)
                if (strcspn(line, "XxEePp") == strlen(line)) { va_end(ap); return d; }
        }
    }
}
 
float get_float(const char *format, ...)
{
    va_list ap; va_start(ap, format);
    while (true)
    {
        string line = _cs50_get_string(&ap, format);
        if (line == NULL) { va_end(ap); return FLT_MAX; }
        if (strlen(line) > 0 && !isspace((unsigned char)line[0]))
        {
            char *tail; errno = 0;
            float f = strtof(line, &tail);
            if (errno == 0 && *tail == '\0' && isfinite(f) && f < FLT_MAX)
                if (strcspn(line, "XxEePp") == strlen(line)) { va_end(ap); return f; }
        }
    }
}
 
int get_int(const char *format, ...)
{
    va_list ap; va_start(ap, format);
    while (true)
    {
        string line = _cs50_get_string(&ap, format);
        if (line == NULL) { va_end(ap); return INT_MAX; }
        if (strlen(line) > 0 && !isspace((unsigned char)line[0]))
        {
            char *tail; errno = 0;
            long n = strtol(line, &tail, 10);
            if (errno == 0 && *tail == '\0' && n >= INT_MIN && n < INT_MAX)
                { va_end(ap); return (int)n; }
        }
    }
}
 
long get_long(const char *format, ...)
{
    va_list ap; va_start(ap, format);
    while (true)
    {
        string line = _cs50_get_string(&ap, format);
        if (line == NULL) { va_end(ap); return LONG_MAX; }
        if (strlen(line) > 0 && !isspace((unsigned char)line[0]))
        {
            char *tail; errno = 0;
            long n = strtol(line, &tail, 10);
            if (errno == 0 && *tail == '\0' && n < LONG_MAX)
                { va_end(ap); return n; }
        }
    }
}
 
static void _cs50_teardown(void)
{
    if (_cs50_strings != NULL)
    {
        for (size_t i = 0; i < _cs50_allocations; i++) free(_cs50_strings[i]);
        free(_cs50_strings);
    }
}
 
#ifdef _MSC_VER
  #pragma section(".CRT$XCU",read)
  #define CS50_INIT_(F,P) static void F(void); __declspec(allocate(".CRT$XCU")) void (*F##_)(void)=F; __pragma(comment(linker,"/include:" P #F "_")) static void F(void)
  #ifdef _WIN64
    #define CS50_INIT(F) CS50_INIT_(F,"")
  #else
    #define CS50_INIT(F) CS50_INIT_(F,"_")
  #endif
#elif defined(__GNUC__)
  #define CS50_INIT(F) static void F(void) __attribute__((constructor)); static void F(void)
#endif
CS50_INIT(_cs50_setup) { setvbuf(stdout, NULL, _IONBF, 0); atexit(_cs50_teardown); }
 
#pragma GCC diagnostic pop
/* ------------------------------------------------------------------ */
/*  End of CS50 library                                                */
/* ------------------------------------------------------------------ */
 