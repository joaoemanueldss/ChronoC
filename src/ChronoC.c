#include "ChronoC.h"
#include <stdio.h>
#include <stdlib.h>

// copia no maximo max-1 caracteres e sempre termina com '\0'
static void copy_text(char *destination, const char *source, int max)
{
    int i = 0;
    while (i < max - 1 && source[i] != '\0')
    {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

// divisivel por 4, exceto os de seculo, que precisam ser divisiveis por 400
int leap_year(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int month, int year)
{
    // o indice e o mes (a posicao 0 nao e usada)
    int m_days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    // fevereiro de ano bissexto tem 29 dias
    if (month == 2 && leap_year(year)) return 29;
    return m_days[month];
}

int valid_date(struct Date d)
{
    // ano, mes e dia precisam estar dentro das faixas do calendario
    if (d.year < 1 || d.month < 1 || d.month > 12) return 0;
    return d.day >= 1 && d.day <= days_in_month(d.month, d.year);
}

void print_date(struct Date d)
{
    // mostra a data seguida de 1 (valida) ou 0 (invalida)
    printf("%02d/%02d/%04d %d\n", d.day, d.month, d.year, valid_date(d));
}

// Aceita valores negativos.
struct Date add_days(struct Date d, int left)
{
    // data invalida ou mais de 100 anos: devolve sem alterar
    if (!valid_date(d) || left > 36525 || left < -36525) return d;
    // caso base da recursao: nao ha mais dias a somar
    if (left == 0) return d;

    // somando: avanca um dia e repete com um dia a menos
    if (left > 0)
    {
        // passou do ultimo dia do mes: vai para o dia 1 do proximo
        if (++d.day > days_in_month(d.month, d.year))
        {
            d.day = 1;
            // passou de dezembro: vai para janeiro do ano seguinte
            if (++d.month > 12)
            {
                d.month = 1;
                d.year++;
            }
        }
        return add_days(d, left - 1);
    }

    // subtraindo: volta um dia e repete com um dia a menos
    if (--d.day < 1)
    {
        // antes de janeiro: vai para dezembro do ano anterior
        if (--d.month < 1)
        {
            d.month = 12;
            d.year--;
        }
        // antes do dia 1: vai para o ultimo dia do mes anterior
        d.day = days_in_month(d.month, d.year);
    }
    return add_days(d, left + 1);
}

int valid_time(struct ClockTime t)
{
    // hora de 0 a 23, minuto e segundo de 0 a 59 e fuso de -12 a +14
    if (t.hour < 0 || t.hour > 23) return 0;
    if (t.minute < 0 || t.minute > 59) return 0;
    if (t.second < 0 || t.second > 59) return 0;
    return t.utc >= -12 && t.utc <= 14;
}

void print_time(struct ClockTime t)
{
    // mostra o horario com o fuso, seguido de 1 (valido) ou 0 (invalido)
    printf("%02d:%02d:%02d UTC%+d %d\n", t.hour, t.minute, t.second, t.utc,
           valid_time(t));
}

long time_to_seconds(struct ClockTime t)
{
    // horas e minutos viram segundos; long evita estouro em int de 16 bits
    return (long)t.hour * 3600 + (long)t.minute * 60 + t.second;
}

struct ClockTime seconds_to_time(long secs, int utc)
{
    // o resto da divisao por um dia (86400 s) faz o horario voltar ao inicio
    // o negativo ganha um dia para ficar entre 0 e 86399
    secs %= 86400;
    if (secs < 0) secs += 86400;

    struct ClockTime t;
    t.utc = utc;
    // divisoes inteiras separam hora, minuto e segundo
    t.hour = (int)(secs / 3600);
    t.minute = (int)((secs % 3600) / 60);
    t.second = (int)(secs % 60);
    return t;
}

struct ClockTime convert_timezone(struct ClockTime time_source, int new_utc,
                                  struct Date *d)
{
    // horario invalido: devolve sem alterar; fuso inexistente: devolve 00:00:00
    if (!valid_time(time_source)) return time_source;
    if (new_utc < -12 || new_utc > 14)
    {
        struct ClockTime zero = {0, 0, 0, 0};
        return zero;
    }

    // a diferenca entre os fusos, em horas, vira segundos e entra no horario
    long dst_secs =
        time_to_seconds(time_source) + (long)(new_utc - time_source.utc) * 3600;

    if (d != NULL)
    {
        // divisao arredondada para baixo: a diferenca pode chegar a 2 dias
        // shift e quantos dias a data avanca (positivo) ou volta (negativo)
        int shift = (int)(dst_secs / 86400);
        if (dst_secs % 86400 < 0) shift--;
        *d = add_days(*d, shift);
    }
    // o horario volta ao intervalo de um dia dentro do novo fuso
    return seconds_to_time(dst_secs, new_utc);
}

double time_to_decimal(struct ClockTime t)
{
    // minuto e segundo viram fracao de hora (divisao com 60.0 e 3600.0, nao inteira)
    return t.hour + t.minute / 60.0 + t.second / 3600.0;
}

struct ClockTime decimal_to_time(double hours, int utc)
{
    // somar 0.5 (ou subtrair, se negativo) arredonda para o segundo mais proximo
    double rounding = hours >= 0 ? 0.5 : -0.5;
    long secs = (long)(hours * 3600.0 + rounding);
    return seconds_to_time(secs, utc);
}

void print_metric_time(struct ClockTime t)
{
    // long long evita overflow onde long tem 32 bits
    // o dia comum (86400 s) corresponde ao dia metrico (100000 s)
    long metric_total = (long)((long long)time_to_seconds(t) * 100000 / 86400);

    // 10000 s metricos = 1 hora, 100 s metricos = 1 minuto
    int m_h = (int)(metric_total / 10000);
    int m_min = (int)((metric_total % 10000) / 100);
    int m_s = (int)(metric_total % 100);

    printf("%02d:%02d:%02d\n", m_h, m_min, m_s);
}

int time_to_bits(struct ClockTime t)
{
    // & 0x1F e & 0x3F limitam cada campo a 5 e 6 bits; << posiciona no int
    return ((t.hour & 0x1F) << 12) | ((t.minute & 0x3F) << 6) | (t.second & 0x3F);
}

struct ClockTime bits_to_time(int packed, int utc)
{
    struct ClockTime t;
    // >> traz o campo para o inicio e & isola os seus bits
    t.hour = (packed >> 12) & 0x1F;
    t.minute = (packed >> 6) & 0x3F;
    t.second = packed & 0x3F;
    t.utc = utc;
    return t;
}

struct EventNode *create_event(const char *description, struct Date d, struct ClockTime t)
{
    // recusa data ou horario invalido
    if (!valid_date(d) || !valid_time(t)) return NULL;

    // reserva memoria para um no; malloc devolve NULL se faltar
    struct EventNode *node = malloc(sizeof *node);
    if (node == NULL) return NULL;

    // copia o texto limitado ao tamanho do campo (63 caracteres)
    copy_text(node->description, description, sizeof node->description);
    node->date = d;
    node->time = t;
    node->next = NULL;
    return node;
}

struct EventNode *add_event_front(struct EventNode *head, const char *description,
                                  struct Date d, struct ClockTime t)
{
    struct EventNode *node = create_event(description, d, t);
    if (node == NULL) return head;
    // o novo no aponta para o antigo primeiro e passa a ser o inicio
    node->next = head;
    return node;
}

void print_events(const struct EventNode *head)
{
    // percorre a lista ate o ultimo no (next igual a NULL)
    for (const struct EventNode *current = head; current != NULL; current = current->next)
    {
        printf("  [%02d/%02d/%04d %02d:%02d:%02d UTC%+d] %s\n", current->date.day,
               current->date.month, current->date.year, current->time.hour,
               current->time.minute, current->time.second, current->time.utc,
               current->description);
    }
}

int save_events(const char *filename, const struct EventNode *head)
{
    // "w" cria o arquivo ou apaga o conteudo que ele tinha
    // formato: dia|mes|ano|hora|minuto|segundo|fuso|descricao
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;

    // ok vira 0 se alguma gravacao ou o fechamento do arquivo falhar
    int ok = 1;
    for (const struct EventNode *current = head; current != NULL; current = current->next)
    {
        if (fprintf(file, "%d|%d|%d|%d|%d|%d|%d|%s\n", current->date.day,
                    current->date.month, current->date.year, current->time.hour,
                    current->time.minute, current->time.second, current->time.utc,
                    current->description) < 0)
        {
            ok = 0;
        }
    }

    if (fclose(file) != 0) ok = 0;
    return ok;
}

struct EventNode *load_events(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) return NULL;

    // tail aponta para onde o proximo no sera ligado (mantem a ordem do arquivo)
    struct EventNode *list = NULL, **tail = &list;
    struct Date d;
    struct ClockTime t;
    char line[256], description[64];

    while (fgets(line, sizeof line, file) != NULL)
    {
        // sem descricao na linha, o texto fica vazio
        description[0] = '\0';
        // linhas com menos de 7 campos sao ignoradas
        if (sscanf(line, "%d|%d|%d|%d|%d|%d|%d|%63[^\n]", &d.day, &d.month, &d.year,
                   &t.hour, &t.minute, &t.second, &t.utc, description) < 7)
            continue;
        // data ou horario invalido: ignora a linha
        if (!valid_date(d) || !valid_time(t)) continue;

        *tail = create_event(description, d, t);
        if (*tail == NULL) break;
        tail = &(*tail)->next;
    }

    fclose(file);
    return list;
}

void free_events(struct EventNode **head)
{
    struct EventNode *current = *head;
    while (current != NULL)
    {
        // guarda o proximo antes de liberar o no atual
        struct EventNode *next = current->next;
        free(current);
        current = next;
    }
    // zera o ponteiro de quem chamou para nao apontar para memoria liberada
    *head = NULL;
}
