#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#define CHUNK 16384 // Tamanho do buffer (16KB)

// Função para compactar o arquivo
int compressao_gzip(const char *nome_arquivo_origem, const char *nome_arquivo_destino) {
    FILE *origem = fopen(nome_arquivo_origem, "rb");
    if (!origem) {
        perror("Erro ao abrir arquivo de origem");
        return -1;
    }

    gzFile destino = gzopen(nome_arquivo_destino, "wb");
    if (!destino) {
        fprintf(stderr, "Erro ao abrir arquivo de destino\n");
        fclose(origem);
        return -1;
    }

    char buffer[CHUNK];
    int bytes_lidos;

    // Lê dados, compacta e grava
    while ((bytes_lidos = fread(buffer, 1, CHUNK, origem)) > 0) {
        gzwrite(destino, buffer, bytes_lidos);
    }

    fclose(origem);
    gzclose(destino);
    printf("Arquivo '%s' compactado com sucesso para '%s'\n", nome_arquivo_origem, nome_arquivo_destino);
    return 0;
}

int main() {
    const char *arquivo_texto = "teste.txt";
    const char *arquivo_compactado = "teste.gz";

    // Criar um arquivo texto para exemplo
    FILE *f = fopen(arquivo_texto, "w");
    fprintf(f, "Este é um arquivo de teste que será compactado pela biblioteca zlib.\n");
    fprintf(f, "A compactação zlib é eficiente e usa algoritmos padrão.\n");
    fclose(f);

    // Chama a função de compactação
    compressao_gzip(arquivo_texto, arquivo_compactado);

    return 0;
}
