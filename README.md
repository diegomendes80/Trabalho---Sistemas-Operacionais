# Trabalho---Sistemas-Operacionais


Ferramenta de linha de comando em C para exploração recursiva de diretórios e inspeção de metadados de arquivos em sistemas de arquivos da família EXT (ext2/ext3/ext4), desenvolvida como trabalho da disciplina de Sistemas Operacionais.

## Equipe

- ALVARO JOSE PASSOS
- DAVID BAIMA MONTE
- DIEGO MENDES DE FREITAS
- VENÍCIUS DE MENEZES LIMA


## Introdução

Sistemas operacionais do tipo Unix expõem o acesso a arquivos e diretórios por meio de um conjunto de chamadas de sistema padronizadas (`opendir`, `readdir`, `stat`, `closedir`, entre outras). Este trabalho consiste no desenvolvimento de um programa em linguagem C que utiliza diretamente essas chamadas de sistema para percorrer recursivamente uma árvore de diretórios e extrair metadados de cada arquivo e subdiretório encontrado, como inode, tamanho, permissões e número de links físicos.

## Objetivos

- Compreender e aplicar na prática as principais chamadas de sistema do Linux para manipulação de diretórios e arquivos.
- Implementar uma varredura recursiva de diretórios em C.
- Extrair e exibir metadados de arquivos obtidos via `struct stat` (inode, tamanho, permissões, links físicos).
- Consolidar estatísticas agregadas do sistema de arquivos analisado (total de arquivos, total de diretórios e espaço total ocupado).
- Relacionar os conceitos teóricos de sistemas de arquivos EXT com seu comportamento observável na prática.

## Descrição do projeto

O programa recebe como argumento de linha de comando o caminho de um diretório a ser analisado:

```bash
./ext_explorer <diretorio>
```

A função `explorarDiretorio()` abre o diretório informado com `opendir()` e itera sobre suas entradas com `readdir()`, ignorando as entradas especiais `.` e `..`. Para cada entrada, o caminho completo é montado com `snprintf()` e a chamada de sistema `stat()` é utilizada para obter uma `struct stat` com os metadados do arquivo.

Para cada item encontrado, o programa imprime:

- Nome (caminho completo)
- Número do inode (`st_ino`)
- Tamanho em bytes (`st_size`)
- Número de links físicos (`st_nlink`)
- Permissões no formato `rwxrwxrwx`, calculadas bit a bit a partir de `st_mode` na função `imprimirPermissoes()`

Se a entrada for um arquivo regular (`S_ISREG`), ela é contabilizada no total de arquivos e seu tamanho é somado ao espaço total ocupado. Se for um diretório (`S_ISDIR`), ela é contabilizada no total de diretórios e a função `explorarDiretorio()` é chamada recursivamente sobre ele, permitindo a varredura completa da árvore de diretórios. Ao final, o diretório é fechado com `closedir()` e o programa exibe um resumo com o total de arquivos, total de diretórios e espaço total ocupado em bytes.

## Testes

Os testes foram realizados compilando o programa com `gcc` e executando-o sobre diretórios de teste com estruturas conhecidas (arquivos de tamanhos variados, subdiretórios aninhados e links físicos), permitindo validar:

- Correta identificação de arquivos regulares versus diretórios.
- Recursão correta em subdiretórios de múltiplos níveis.
- Cálculo correto das permissões `rwxrwxrwx` para diferentes combinações de modo.
- Consistência entre a soma manual dos tamanhos dos arquivos de teste e o valor de "Espaço total" exibido no resumo final.
- Tratamento de erro ao informar um diretório inexistente ou sem permissão de leitura, verificando a mensagem de erro gerada por `perror()`.


## O sistema de arquivos EXT

A família de sistemas de arquivos **EXT** (Extended File System), atualmente em sua quarta geração (**ext4**), é o sistema de arquivos nativo mais utilizado em distribuições Linux. Ela organiza os dados em **blocos** agrupados em **grupos de blocos**, e cada arquivo ou diretório é representado por um **inode**, uma estrutura de dados que armazena seus metadados (tamanho, permissões, dono, timestamps e ponteiros para os blocos de dados), mas não o seu nome. O ext4 trouxe melhorias como extents, suporte a journaling para maior confiabilidade após falhas, e limites de tamanho de arquivo e partição muito maiores que os de seus antecessores.

## Diagrama de blocos do projeto

```mermaid
flowchart TD
    A["main() - recebe diretorio via argv"] --> B["explorarDiretorio(caminho)"]
    B --> C["opendir(caminho)"]
    C -->|falhou| C1["perror + return"]
    C -->|sucesso| D["readdir(dir) em loop"]
    D -->|entrada == NULL| H["closedir(dir)"]
    D -->|entrada valida| E["monta caminho completo\ncom snprintf"]
    E --> F["stat(caminhoCompleto, &info)"]
    F -->|falhou| F1["perror + continue"]
    F -->|sucesso| G["imprime Nome, Inode,\nTamanho, Links"]
    G --> I["imprimirPermissoes(st_mode)"]
    I --> J{"S_ISREG ou S_ISDIR?"}
    J -->|arquivo regular| K["totalArquivos++\nespacoTotal += tamanho"]
    J -->|diretorio| L["totalDiretorios++\nchamada recursiva:\nexplorarDiretorio(caminhoCompleto)"]
    K --> D
    L --> D
    H --> M["main() imprime resumo:\nArquivos, Diretorios, Espaco total"]
```

## Uso de Inteligência Artificial

Durante o desenvolvimento do projeto, foi utilizada uma ferramenta de IA (Claude) como apoio ao estudo das chamadas de sistema envolvidas, sem geração automática do código final do trabalho. Os prompts utilizados e um resumo das respostas obtidas estão descritos abaixo:

**Prompt 1:** "Quais chamadas de sistema em C são mais utilizadas para acessar informações de arquivos e diretórios no Linux?"

**Resposta:** explicação sobre as chamadas `stat()`, `opendir()`, `readdir()`, `open()`, `read()` e `close()`, indicando a finalidade de cada uma no acesso a metadados e conteúdo de arquivos e diretórios.

**Prompt 2:** "Explique como a função stat() funciona e quais informações ela retorna sobre um arquivo no Linux."

**Resposta:** explicação da estrutura `struct stat`, incluindo o inode (`st_ino`), o tamanho (`st_size`), as permissões (`st_mode`) e o número de links (`st_nlink`).

**Prompt 3:** "Como percorrer todos os arquivos de um diretório em C utilizando opendir() e readdir()?"

**Resposta:** explicação do fluxo de abertura do diretório, leitura das entradas e fechamento com `closedir()`.
