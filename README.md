# ChronoC

Biblioteca em linguagem C voltada ao tratamento de datas, horários e conversões de fusos horários (UTC), incorporando unidades alternativas de medição do tempo, como horas decimais e tempo métrico decimal. Permite registrar eventos em memória dinâmica com lista encadeada, compactar horários em bits e salvar ou carregar registros em arquivo texto.

## Estrutura do projeto

- `ChronoC.h`: definições das estruturas (`struct Date`, `struct ClockTime`, `struct EventNode`) e protótipos das funções.
- `ChronoC.c`: implementação das funções de calendário, fusos horários, conversão decimal/métrica, operações bit a bit, lista encadeada e persistência em arquivo.
- `main.c`: programa de demonstração e validação das funcionalidades da biblioteca.

## Compilação e execução

```bash
gcc -Wall main.c ChronoC.c -o chrono
./chrono
```

## Funções

### Calendário

| Função | O que faz |
|---|---|
| `leap_year` | diz se o ano é bissexto |
| `days_in_month` | informa quantos dias o mês tem |
| `valid_date` | retorna 1 se a data existe e 0 se não existe |
| `print_date` | mostra a data e se ela é válida |
| `add_days` | soma dias a uma data (recursiva; aceita negativos) |

### Horários e fusos

| Função | O que faz |
|---|---|
| `valid_time` | retorna 1 se o horário e o fuso são válidos e 0 se não são |
| `print_time` | mostra o horário e se ele é válido |
| `time_to_seconds` | converte o horário em segundos desde 00:00:00 |
| `seconds_to_time` | converte segundos em horário, dentro de um dia |
| `convert_timezone` | muda o fuso do horário e ajusta a data |
| `time_to_decimal` | converte o horário em horas decimais |
| `decimal_to_time` | converte horas decimais em horário |
| `print_metric_time` | mostra o horário no tempo métrico decimal |

### Bits

| Função | O que faz |
|---|---|
| `time_to_bits` | compacta hora, minuto e segundo em um `int` |
| `bits_to_time` | recupera o horário a partir do `int` compactado |

### Eventos, memória e arquivos

| Função | O que faz |
|---|---|
| `create_event` | aloca um novo evento |
| `add_event_front` | insere um evento no início da lista |
| `print_events` | mostra todos os eventos da lista |
| `save_events` | grava os eventos em um arquivo texto |
| `load_events` | lê os eventos de um arquivo e monta a lista |
| `free_events` | libera a memória da lista |

## Saída do programa de demonstração


```text
Data +3 dias 28/02/2024 02/03/2024
Brasil 14:30:00
Japao 02:30:00 (03/03/2024)
Decimal 14.50
14:30:00 UTC-3 1
Metrico 06:04:16
Bits 0xE780 -> 14:30:00

Memoria
  [03/03/2024 02:30:00 UTC+9] Entrega do projeto
  [28/02/2024 14:30:00 UTC-3] Reuniao inicial

Arquivo
  [03/03/2024 02:30:00 UTC+9] Entrega do projeto
  [28/02/2024 14:30:00 UTC-3] Reuniao inicial

Validacao
28/02/2024 1
29/02/2023 0
14:30:00 UTC-3 1
25:00:00 UTC-3 0
```

Nas validações, `1` significa válido e `0` significa inválido.
