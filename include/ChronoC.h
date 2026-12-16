#ifndef CHRONOC_H
#define CHRONOC_H

/**
 * Data do calendário.
 *   day: dia; month: mês (1 a 12); year: ano (a partir de 1).
 */
struct Date
{
    int day;
    int month;
    int year;
};

/**
 * Horário com fuso.
 *   hour: 0 a 23; minute: 0 a 59; second: 0 a 59; utc: fuso em horas (-12 a +14).
 */
struct ClockTime
{
    int hour;
    int minute;
    int second;
    int utc;
};

/**
 * Elemento da lista encadeada de eventos.
 *   description: texto (até 63 caracteres); date: data; time: horário; e
 *   next: próximo evento (NULL se for o último).
 */
struct EventNode
{
    char description[64];
    struct Date date;
    struct ClockTime time;
    struct EventNode *next;
};

/**
 * Diz se o ano é bissexto.
 * Parâmetros: year. Retorno: 1 se é, 0 se não é.
 */
int leap_year(int year);
/**
 * Informa quantos dias o mês tem.
 * Parâmetros: month (1 a 12) e year. Retorno: os dias, ou 0 se o mês é inválido.
 */
int days_in_month(int month, int year);
/**
 * Verifica se a data existe no calendário.
 * Parâmetros: d. Retorno: 1 se é válida, 0 se não é.
 */
int valid_date(struct Date d);
/**
 * Mostra a data e se ela é válida.
 * Parâmetros: d. Retorno: nenhum. Saída: "DD/MM/AAAA 1" ou "DD/MM/AAAA 0".
 */
void print_date(struct Date d);
/**
 * Soma dias a uma data (recursiva).
 * Parâmetros: d (válida) e left (dias; negativo subtrai; até 36525).
 * Retorno: a nova data, ou d sem alterar se d é inválida ou left passa do limite.
 */
struct Date add_days(struct Date d, int left);
/**
 * Verifica se o horário e o fuso são válidos.
 * Parâmetros: t. Retorno: 1 se está nas faixas, 0 se não está.
 */
int valid_time(struct ClockTime t);
/**
 * Mostra o horário e se ele é válido.
 * Parâmetros: t. Retorno: nenhum. Saída: "HH:MM:SS UTC-3 1" ou "... 0".
 */
void print_time(struct ClockTime t);
/**
 * Converte o horário em segundos desde 00:00:00 (sem usar o fuso).
 * Parâmetros: t. Retorno: os segundos, de 0 a 86399.
 */
long time_to_seconds(struct ClockTime t);
/**
 * Converte segundos em horário, voltando ao início a cada 24 horas.
 * Parâmetros: secs (aceita negativos) e utc (fuso do resultado). Retorno: o horário.
 */
struct ClockTime seconds_to_time(long secs, int utc);
/**
 * Converte o horário para outro fuso e, se pedido, ajusta a data.
 * Parâmetros: time_source (origem), new_utc (destino) e d (data ou NULL).
 * Retorno: o horário no novo fuso; time_source se for inválido, ou 00:00:00 UTC+0
 *          se new_utc não existir.
 */
struct ClockTime convert_timezone(struct ClockTime time_source, int new_utc,
                                  struct Date *d);
/**
 * Converte o horário em horas decimais (sem usar o fuso).
 * Parâmetros: t. Retorno: as horas (14:30:00 vira 14.5).
 */
double time_to_decimal(struct ClockTime t);
/**
 * Converte horas decimais em horário, arredondando para o segundo mais próximo.
 * Parâmetros: hours e utc (fuso do resultado). Retorno: o horário (14.5 vira 14:30:00).
 */
struct ClockTime decimal_to_time(double hours, int utc);
/**
 * Mostra o horário no tempo métrico decimal (um dia = 100000 segundos).
 * Parâmetros: t. Retorno: nenhum. Saída: "HH:MM:SS" métrico.
 */
void print_metric_time(struct ClockTime t);
/**
 * Compacta hora, minuto e segundo em um int (sem o fuso).
 * Parâmetros: t. Retorno: o int, com a hora nos bits 12 a 16, o minuto nos 6 a 11
 * e o segundo nos 0 a 5.
 */
int time_to_bits(struct ClockTime t);
/**
 * Recupera o horário compactado por time_to_bits.
 * Parâmetros: packed e utc (fuso do resultado). Retorno: o horário.
 */
struct ClockTime bits_to_time(int packed, int utc);
/**
 * Aloca um novo evento (malloc).
 * Parâmetros: description (cortada em 63 caracteres), d e t.
 * Retorno: o evento, ou NULL se d ou t são inválidos ou se falta memória.
 */
struct EventNode *create_event(const char *description, struct Date d,
                               struct ClockTime t);
/**
 * Cria um evento e o coloca no início da lista.
 * Parâmetros: head (início; NULL se vazia), description, d e t.
 * Retorno: o novo início, ou head sem alterar se o evento não é criado.
 */
struct EventNode *add_event_front(struct EventNode *head, const char *description,
                                  struct Date d, struct ClockTime t);
/**
 * Mostra todos os eventos da lista.
 * Parâmetros: head (se NULL, não mostra nada). Retorno: nenhum.
 */
void print_events(const struct EventNode *head);
/**
 * Grava os eventos em um arquivo texto, um por linha.
 * Parâmetros: filename (criado ou sobrescrito) e head. Retorno: 1 se gravou, 0 se não.
 */
int save_events(const char *filename, const struct EventNode *head);
/**
 * Lê os eventos de um arquivo gravado por save_events (ignora linhas inválidas).
 * Parâmetros: filename. Retorno: o início da lista, ou NULL se não abrir ou não
 * houver eventos válidos. Libere com free_events.
 */
struct EventNode *load_events(const char *filename);
/**
 * Libera toda a lista da memória.
 * Parâmetros: head (ponteiro duplo, para zerar o início). Retorno: nenhum (*head = NULL).
 */
void free_events(struct EventNode **head);

#endif
