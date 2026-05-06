# Projeto Compactação de Arquivos em C utilizando GZIP

Projeto desenvolvido na linguagem C para demonstrar como realizar compactação de arquivos utilizando a biblioteca `zlib` e gerar arquivos `.gz`.

---

# Objetivo

Este projeto tem como objetivo demonstrar:

- Manipulação de arquivos em C
- Leitura de arquivos texto
- Escrita de arquivos compactados
- Utilização da biblioteca `zlib`
- Processo de compilação com bibliotecas externas

---

# Estrutura do Projeto

```text
projzipC06052026/
│
├── exemplo.c
├── output/
└── README.md
```

---

# Biblioteca Utilizada

O projeto utiliza a biblioteca:

- zlib

Funções utilizadas:

| Função | Descrição |
|---|---|
| `gzopen()` | Cria ou abre um arquivo `.gz` |
| `gzwrite()` | Escreve dados compactados |
| `gzclose()` | Fecha o arquivo compactado |

---

# Explicação do Código

## 1. Inclusão das Bibliotecas

```c
#include <stdio.h>
#include <string.h>
#include <zlib.h>
```

### Bibliotecas utilizadas

| Biblioteca | Função |
|---|---|
| `stdio.h` | Entrada e saída de dados |
| `string.h` | Manipulação de strings |
| `zlib.h` | Compactação GZIP |

---

# Função de Compactação

```c
void compressao_gzip(const char *arquivoEntrada,
                     const char *arquivoSaida)
```

Esta função recebe:

- Nome do arquivo original
- Nome do arquivo compactado `.gz`

---

# Abertura do Arquivo Original

```c
FILE *entrada = fopen(arquivoEntrada, "rb");
```

Modo `rb`:

- `r` → leitura
- `b` → modo binário

---

# Criação do Arquivo Compactado

```c
gzFile saida = gzopen(arquivoSaida, "wb");
```

Modo `wb`:

- `w` → escrita
- `b` → binário

---

# Processo de Compactação

```c
while ((bytesLidos = fread(buffer, 1,
       sizeof(buffer), entrada)) > 0)
{
    gzwrite(saida, buffer, bytesLidos);
}
```

O programa:

1. Lê partes do arquivo original
2. Compacta os dados
3. Grava no arquivo `.gz`

---

# Fechamento dos Arquivos

```c
fclose(entrada);
gzclose(saida);
```

Importante para:

- liberar memória
- salvar corretamente os dados
- evitar corrupção do arquivo

---

# Código Completo

```c
#include <stdio.h>
#include <string.h>
#include <zlib.h>

void compressao_gzip(const char *arquivoEntrada,
                     const char *arquivoSaida)
{
    FILE *entrada = fopen(arquivoEntrada, "rb");

    if (entrada == NULL)
    {
        printf("Erro ao abrir arquivo de entrada\n");
        return;
    }

    gzFile saida = gzopen(arquivoSaida, "wb");

    if (saida == NULL)
    {
        printf("Erro ao criar arquivo compactado\n");
        fclose(entrada);
        return;
    }

    char buffer[1024];
    int bytesLidos;

    while ((bytesLidos = fread(buffer, 1,
           sizeof(buffer), entrada)) > 0)
    {
        gzwrite(saida, buffer, bytesLidos);
    }

    fclose(entrada);
    gzclose(saida);

    printf("Arquivo compactado com sucesso!\n");
}

int main()
{
    compressao_gzip("texto.txt", "texto.gz");
    return 0;
}
```

---

# Como Compilar

## Linux / macOS

Utilize o comando:

```bash
gcc -Wall -Wextra -g3 exemplo.c -o output/exemplo -lz
```

---

# Explicação dos Parâmetros

| Parâmetro | Descrição |
|---|---|
| `-Wall` | Habilita avisos do compilador |
| `-Wextra` | Avisos adicionais |
| `-g3` | Informações para debug |
| `-o` | Nome do executável |
| `-lz` | Linka a biblioteca zlib |

---

# Executando o Projeto

Após compilar:

```bash
./output/exemplo
```

---

# Resultado Esperado

O programa irá gerar:

```text
texto.gz
```

Arquivo compactado no formato GZIP.

---

# Possíveis Erros

## Erro

```text
Undefined symbols for architecture arm64
```

### Solução

Adicionar:

```bash
-lz
```

na compilação.

---

# Instalação da zlib

## macOS (Homebrew)

```bash
brew install zlib
```

---

## Ubuntu / Debian

```bash
sudo apt install zlib1g-dev
```

---

# Melhorias Futuras

- Compactar múltiplos arquivos
- Interface via terminal
- Escolha dinâmica do arquivo
- Descompactação `.gz`
- Compactação `.zip`
- Interface gráfica

---

# Autor

Projeto utilizado para fins acadêmicos na disciplina de Laboratório de Programação utilizando Linguagem C.

Prof. Dr. André Silva  
UNIARA
