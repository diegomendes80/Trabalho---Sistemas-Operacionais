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


//essa função recebe o modo do arquivo e imprime as permissões correspondentes no formato rwxrwxrwx
//r = leitura, w = escrita, x = execução 
void imprimirPermissoes(mode_t mode)
{
    //aqui nesse print pegmaos o modo do arquivo e verificamos se ele tem permissão de leitura, escrita e execução para o usuário, grupo e outros. 
    //ir = read, iw = write, ix = execute
    //usr = user, grp = group, oth = others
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

//essa é a função principal que explora o diretório passado como argumento e imprime informações sobre os arquivos e subdiretórios encontrados.
void explorarDiretorio(const char *caminho)
{
    DIR *dir;
    //essa é a estrutura que representa uma entrada de diretório, que contém informações sobre o arquivo ou subdiretório encontrado.
    struct dirent *entrada; 

    dir = opendir(caminho); //aqui ocorre a primeira chamada de sistema ao sistema operacional, que é a função opendir, que abre o diretório passado como argumento e retorna um ponteiro para a estrutura DIR, que representa o diretório aberto.

    //tratamento de erro
    if (dir == NULL)
    {
        perror("Erro ao abrir diretorio");
        return;
    }

    //aqio é feita a próxima chamada de sistema, que é a função readdir, que lê a próxima entrada do diretório aberto e retorna um ponteiro para a estrutura dirent, que representa a entrada lida.
    while ((entrada = readdir(dir)) != NULL)
    {
        //fazemos essa verificação para ignorar as entradas "." e "..", que representam o próprio diretório e o diretório pai, respectivamente.
        if (strcmp(entrada->d_name, ".") == 0 ||
            strcmp(entrada->d_name, "..") == 0)
        {
            continue;
        }

        char caminhoCompleto[PATH_MAX];

        //juntamos o caminho do diretório com o nome da entrada para obter o caminho completo do arquivo ou subdiretório encontrado.
        snprintf(
            caminhoCompleto,
            sizeof(caminhoCompleto), //o sizeof(caminhoCompleto) é usado para garantir que não ocorra estouro de buffer ao concatenar as strings.
            "%s/%s",
            caminho,
            entrada->d_name
        );

        //aqui usamos uma struct pra armazenar as informações de cada arquivo no diretorio
        //
        struct stat info;

        //a chamada de sistema stat chama o sistema operacional para obter informações sobre o arquivo ou subdiretório encontrado, como tamanho, permissões, número de links físicos, etc. O ext com o inode é usado para identificar o arquivo de forma única no sistema de arquivos.
        if (stat(caminhoCompleto, &info) == -1)
        {
            perror("stat");
            continue;
        }

        //aqui apenas é feita a impressão dos dados obtidos
        printf("\n----------------------------------\n");
        printf("Nome: %s\n", caminhoCompleto);
        printf("Inode: %lu\n", info.st_ino);
        printf("Tamanho: %ld bytes\n", info.st_size);
        printf("Links fisicos: %lu\n", info.st_nlink);

        printf("Permissoes: ");
        imprimirPermissoes(info.st_mode);
        printf("\n");

        //parte de recursão onde é feita a verificação se o arquivo é um diretório ou um arquivo comum, e caso seja um diretório, a função explorarDiretorio é chamada novamente para explorar o subdiretório encontrado.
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

    //ao final da exploração do diretório, a chamada de sistema closedir é chamada para fechar o diretório aberto e liberar os recursos alocados pelo sistema operacional.
    closedir(dir);
}

int main(int argc, char *argv[])
{
    //caso o usuario nao informe nenhum diretorio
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