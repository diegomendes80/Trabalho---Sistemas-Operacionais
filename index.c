#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>

long totalArquivos = 0;
long totalDiretorios = 0;
long long espacoTotal = 0;

void imprimirPermissoes(mode_t mode)
{
    printf(
        "%c%c%c%c%c%c%c%c%c",
        (mode & S_IRUSR) ? 'r' : '-',
        (mode & S_IWUSR) ? 'w' : '-',
        (mode & S_IXUSR) ? 'x' : '-',
        (mode & S_IRGRP) ? 'r' : '-',
        (mode & S_IWGRP) ? 'w' : '-',
        (mode & S_IXGRP) ? 'x' : '-',
        (mode & S_IROTH) ? 'r' : '-',
        (mode & S_IWOTH) ? 'w' : '-',
        (mode & S_IXOTH) ? 'x' : '-'
    );
}

void explorarDiretorio(const char *caminho)
{
    DIR *dir;
    struct dirent *entrada;

    dir = opendir(caminho);

    if (dir == NULL)
    {
        perror("Erro ao abrir diretorio");
        return;
    }

    while ((entrada = readdir(dir)) != NULL)
    {
        if (strcmp(entrada->d_name, ".") == 0 ||
            strcmp(entrada->d_name, "..") == 0)
        {
            continue;
        }

        char caminhoCompleto[PATH_MAX];

        snprintf(
            caminhoCompleto,
            sizeof(caminhoCompleto),
            "%s/%s",
            caminho,
            entrada->d_name
        );

        struct stat info;

        if (stat(caminhoCompleto, &info) == -1)
        {
            perror("stat");
            continue;
        }

        printf("\n----------------------------------\n");
        printf("Nome: %s\n", caminhoCompleto);
        printf("Inode: %lu\n", info.st_ino);
        printf("Tamanho: %ld bytes\n", info.st_size);
        printf("Links fisicos: %lu\n", info.st_nlink);

        printf("Permissoes: ");
        imprimirPermissoes(info.st_mode);
        printf("\n");

        if (S_ISREG(info.st_mode))
        {
            totalArquivos++;
            espacoTotal += info.st_size;
        }
        else if (S_ISDIR(info.st_mode))
        {
            totalDiretorios++;
            explorarDiretorio(caminhoCompleto);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Uso: %s <diretorio>\n", argv[0]);
        return 1;
    }

    printf("=== EXT Explorer ===\n");
    printf("Diretorio analisado: %s\n", argv[1]);

    explorarDiretorio(argv[1]);

    printf("\n==================================\n");
    printf("RESUMO\n");
    printf("Arquivos: %ld\n", totalArquivos);
    printf("Diretorios: %ld\n", totalDiretorios);
    printf("Espaco total: %lld bytes\n", espacoTotal);
    printf("==================================\n");

    return 0;
}