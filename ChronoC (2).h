#ifndef CHRONOC_H
#define CHRONOC_H

// data do calendário
struct Date
{
    int day;
    int month;
    int year;
};

// horário com fuso
struct ClockTime
{
    int hour;
    int minute;
    int second;
    int utc; // fuso em horas (-12 a +14)
};

struct EventNode // lista encadeada de eventos
{
    char description[64];
    struct Date date;
    struct ClockTime time;
    struct EventNode *next;
};

// Calendário
// 1 se o ano é bissexto
int leap_year(int year);
// quantos dias o mês tem (0 se inválido)
int days_in_month(int month, int year);
// 1 se a data existe
int valid_date(struct Date d);
// mostra a data e 1 ou 0
void print_date(struct Date d);
// soma dias (recursiva; aceita negativos, até 100 anos)
struct Date add_days(struct Date d, int left);

// Horários e fusos
// 1 se o horário e o fuso são válidos
int valid_time(struct ClockTime t);
// mostra o horário e 1 ou 0
void print_time(struct ClockTime t);
// segundos desde 00:00:00
long time_to_seconds(struct ClockTime t);
// segundos viram horário (volta após 24h)
struct ClockTime seconds_to_time(long secs, int utc);
// muda o fuso e ajusta d se o dia mudar
struct ClockTime convert_timezone(struct ClockTime time_source, int new_utc,
                                  struct Date *d);
// horário em decimal (14:30 vira 14.5)
double time_to_decimal(struct ClockTime t);
// decimal vira horário
struct ClockTime decimal_to_time(double hours, int utc);
// escala métrica: um dia = 100000 segundos
void print_metric_time(struct ClockTime t);

// Bits (hora, minuto e segundo; o fuso fica de fora)
// compacta o horário em um int
int time_to_bits(struct ClockTime t);
// recupera o horário; o fuso é informado
struct ClockTime bits_to_time(int packed, int utc);

// Eventos, memória e arquivos
// aloca um evento (NULL se falhar)
struct EventNode *create_event(const char *description, struct Date d,
                               struct ClockTime t);
// insere no início e retorna a nova lista
struct EventNode *add_event_front(struct EventNode *head, const char *description,
                                  struct Date d, struct ClockTime t);
// mostra todos os eventos
void print_events(const struct EventNode *head);
// grava no arquivo (1 = deu certo)
int save_events(const char *filename, const struct EventNode *head);
// lê do arquivo e monta a lista
struct EventNode *load_events(const char *filename);
// libera a memória e zera o ponteiro
void free_events(struct EventNode **head);

#endif
