#   Sistema Inteligente de Monitoramento Climático
Este projeto consiste em uma estação meteorológica que utiliza Arduino, ESP32 e Raspberry Pi para coleta, transmissão e armazenamento de dados climáticos.

## O SIMC coleta e monitora os seguintes dados:
- Altitude
- Luminosidade
- Nível da água
- Pressão atmosférica
- Radiação ultravioleta (UV)
- Temperatura
- Umidade do ar
- Umidade do solo
- Pluviosidade
- Velocidade e direção do vento

## Arquitetura do Sistema
- Arduino: responsável pela leitura do pluviômetro e do anemômetro, incluindo o indicador de direção do vento. Os dados são enviados via comunicação serial;
- ESP32: recebe os dados do Arduino e coleta informações dos demais sensores ambientais. Em seguida, organiza os dados em formato JSON e os transmite;
- Raspberry Pi: recebe os dados enviados pelo ESP32 e executa o código responsável por armazená-los em um banco de dados, permitindo posterior análise.
