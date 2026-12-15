# ChronoC

Biblioteca em linguagem C voltada ao tratamento de datas, horários e conversões de fusos horários (UTC), incorporando unidades alternativas de medição do tempo, como horas decimais e tempo métrico decimal. Permite registrar eventos em memória dinâmica com lista encadeada, compactar horários em bits e salvar ou carregar registros em arquivo texto.

## Estrutura do projeto

- `ChronoC.h`: definições das estruturas (`struct Date`, `struct ClockTime`, `struct EventNode`) e protótipos das funções.
- `ChronoC.c`: implementação das funções de calendário, fusos horários, conversão decimal/métrica, operações bit a bit, lista encadeada e persistência em arquivo.
- `main.c`: programa de demonstração e validação das funcionalidades da biblioteca.

## Compilação e execução

```bash
gcc -Wall -Wextra main.c ChronoC.c -o chronoc_teste
./chronoc_teste
