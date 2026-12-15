#include <stdio.h>
#include "ChronoC.h"

int main(void)
{
    struct Date date_start = {28, 2, 2024};
    struct Date date_end = add_days(date_start, 3);
    printf("Data +3 dias %02d/%02d/%04d %02d/%02d/%04d\n", date_start.day,
           date_start.month, date_start.year, date_end.day, date_end.month,
           date_end.year);

    struct ClockTime time_br = {14, 30, 0, -3};
    struct Date date_jp = date_end;
    struct ClockTime time_jp = convert_timezone(time_br, 9, &date_jp);
    printf("Brasil %02d:%02d:%02d\nJapao %02d:%02d:%02d (%02d/%02d/%04d)\n", time_br.hour,
           time_br.minute, time_br.second, time_jp.hour, time_jp.minute, time_jp.second,
           date_jp.day, date_jp.month, date_jp.year);

    printf("Decimal %.2f\n", time_to_decimal(time_br));
    struct ClockTime time_dec = decimal_to_time(14.5, -3);
    print_time(time_dec);
    printf("Metrico ");
    print_metric_time(time_br);

    int bits = time_to_bits(time_br);
    struct ClockTime time_unp = bits_to_time(bits, time_br.utc);
    printf("Bits 0x%X -> %02d:%02d:%02d\n", (unsigned)bits, time_unp.hour,
           time_unp.minute, time_unp.second);

    struct EventNode *schedule = NULL;
    schedule = add_event_front(schedule, "Reuniao inicial", date_start, time_br);
    schedule = add_event_front(schedule, "Entrega do projeto", date_jp, time_jp);

    printf("\nMemoria\n");
    print_events(schedule);

    int saved = save_events("eventos.txt", schedule);
    free_events(&schedule);
    if (!saved)
    {
        printf("Erro ao salvar\n");
        return 1;
    }

    struct EventNode *loaded = load_events("eventos.txt");
    printf("\nArquivo\n");
    print_events(loaded);

    free_events(&loaded);
    printf("\nValidacao\n");
    struct Date date_bad = {29, 2, 2023};
    struct ClockTime time_bad = {25, 0, 0, -3};
    print_date(date_start);
    print_date(date_bad);
    print_time(time_br);
    print_time(time_bad);

    return 0;
}
