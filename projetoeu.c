#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <ctype.h>

#define numMax_User 100
#define numMax_Animal 100
#define tam_email 100
#define tam_senha 100
#define tam_nome 100

#define tam_nomeAnimal 50
#define tam_especie 50
#define tam_raca 50
#define tam_cor 50
#define tam_local 120

//funcao p/ substituir getch() -> gerada por IA
int meu_getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// dados do login(usuario)
typedef struct {
    char nome[tam_nome];
    char email[tam_email];
    char senha[tam_senha];
} USUARIOS;

USUARIOS usuario[numMax_User];
int total_Usuarios = 0;


//cadastro do animal
typedef struct {
    char nome_animal [tam_nomeAnimal];
    char especie [tam_especie];
    char raca [tam_raca];
    char cor [tam_cor];
    char local_Perdido [tam_local];
} ANIMAL;

ANIMAL animais[numMax_Animal];
int total_Animais = 0;

//limpar a tela
void limparTela() {
    system("clear");
}

void cadastrarAnimal() {
    limparTela();

    if (total_Animais >= numMax_Animal) {
        printf("ERRO: limite de animais atingido!\n");
        sleep(1);
        return;
    }

    printf("\n============================================================\n");
    printf("                  Cadastre aqui seu aumigo!\n");
    printf("\n============================================================\n");

    
    printf("Qual o nome do animal?\n ");
    scanf(" %[^\n]", animais[total_Animais].nome_animal);

    printf("Qual a espécie?\n ");
    scanf(" %[^\n]", animais[total_Animais].especie);

    printf("Qual a raça?\n ");
    scanf(" %[^\n]", animais[total_Animais].raca);

    printf("Qual a cor?\n ");
    scanf(" %[^\n]", animais[total_Animais].cor);

    printf("Por fim, onde foi o último local em que ele(a) foi visto(a)?\n ");
    scanf(" %[^\n]", animais[total_Animais].local_Perdido);

    printf("Perfeito! o %s já foi cadastrado no sistema.\n", animais[total_Animais].nome_animal);
    total_Animais++; 
    
    sleep(1);
    printf("Boa sorte nas buscas, e lamentamos pelo acontecimento!\n");
    sleep(1);
}

//arrays p/ verificação da senha 
char senhaCriada[60];
char senhaDigitada[60];

//cadastro de usuario
void cadastrarUsuario() {
    limparTela();

    if (total_Usuarios >= numMax_User) {
        char ch;
        printf("ERRO: limite de usuários atingido!\n");
        sleep(1);
        printf("Pressione qualquer tecla para voltar.\n");
        ch = meu_getch();
        return;
    }

    printf("\n============================================================\n");
    printf("                        Criar nova conta\n");
    printf("\n============================================================\n");

    printf("Nome completo:\n ");
    scanf(" %[^\n]", usuario[total_Usuarios].nome);

    printf("E-Mail:\n ");
    scanf(" %[^\n]", usuario[total_Usuarios].email);

    printf("Senha\n ");
    scanf("%59s", senhaCriada);
    
    printf("Digite a senha novamente:\n ");
    scanf("%59s", senhaDigitada);

    if (strcmp(senhaCriada, senhaDigitada) == 0) {

        strcpy(usuario[total_Usuarios].senha, senhaCriada);
        total_Usuarios++;
        printf("Cadastro realizado com sucesso!\n");
        sleep(1);
    } else {
        printf("As senhas não coincidem! Cadastro cancelado.\n");
        sleep(1);
    }
}

// funcao auxiliar: verifica se 'termo' aparece dentro de 'texto',
// ignorando maiúsculas/minúsculas (busca por aproximação)
int contemIgnorandoCase(const char *texto, const char *termo) {
    int texto_len = strlen(texto);
    int termo_len = strlen(termo);

    if (termo_len == 0) {
        return 1; // termo vazio -> não restringe a busca
    }

    for (int i = 0; i <= texto_len - termo_len; i++) {
        int igual = 1;
        for (int j = 0; j < termo_len; j++) {
            if (tolower((unsigned char)texto[i + j]) != tolower((unsigned char)termo[j])) {
                igual = 0;
                break;
            }
        }
        if (igual) {
            return 1;
        }
    }
    return 0;
}

void buscarAnimal() {
    limparTela();

    printf("\n============================================================\n");
    printf("                     Bem-vindo às buscas!\n");
    printf("\n============================================================\n");

    if (total_Animais == 0) {
        printf("\nAinda não há nenhum animal cadastrado no sistema.\n");
        printf("Digite qualquer tecla para retornar.\n");
        meu_getch();
        return;
    }

    char especie_busca[tam_especie];
    char raca_busca[tam_raca];
    char cor_busca[tam_cor];
    char local_busca[tam_local];

    printf("Qual a espécie a ser procurada?\n ");
    scanf(" %[^\n]", especie_busca);

    printf("Qual a raça do animal?\n ");
    scanf(" %[^\n]", raca_busca);

    printf("Qual a cor do animal?\n ");
    scanf(" %[^\n]", cor_busca);

    printf("Qual local deseja buscar?\n ");
    scanf(" %[^\n]", local_busca);

    int encontrados = 0;

    printf("\n============================================================\n");
    printf("                     Resultados da busca\n");
    printf("============================================================\n");

    for (int i = 0; i < total_Animais; i++) {
        if (contemIgnorandoCase(animais[i].especie, especie_busca) &&
            contemIgnorandoCase(animais[i].raca, raca_busca) &&
            contemIgnorandoCase(animais[i].cor, cor_busca) &&
            contemIgnorandoCase(animais[i].local_Perdido, local_busca)) {

            encontrados++;
            printf("\n[%d] Nome: %s\n", encontrados, animais[i].nome_animal);
            printf("    Espécie: %s\n", animais[i].especie);
            printf("    Raça: %s\n", animais[i].raca);
            printf("    Cor: %s\n", animais[i].cor);
            printf("    Último local visto: %s\n", animais[i].local_Perdido);
        }
    }

    if (encontrados == 0) {
        printf("\nNenhum animal encontrado com esses critérios.\n");
    } else {
        printf("\nTotal encontrado: %d animal(is).\n", encontrados);
    }

    printf("\nDigite qualquer tecla para voltar ao menu.\n");
    meu_getch();
}

int login() {
    char email [tam_email];
    char senha [tam_senha];
    limparTela();

    printf("\n============================================================\n");
    printf("                          Fazer login\n");
    printf("\n============================================================\n");

    printf("\nDigite o seu e-mail:\n ");
    scanf(" %[^\n]", email);

    int encontrado = 0;
    int indice_usuario = -1;

   //verificacao da lista 
    for (int i = 0; i < total_Usuarios; i++) {
        if (strcmp(usuario[i].email, email) == 0) {
            encontrado = 1;
            indice_usuario = i;
            break; 
        }
    }

    // se mesmo dps de procurar, continuar 0
    if (encontrado == 0) {
        printf("Este e-mail não foi registrado, por favor, faça o cadastro.\n");
        printf("Digite qualquer tecla para retornar.\n");
        meu_getch();
        return 0; //volta p/ menu inicial
    }

    printf("Digite sua senha:\n ");
    scanf(" %[^\n]", senha);

    //verificacao da senha
    if (strcmp(usuario[indice_usuario].senha, senha) == 0) {
        printf("\nLogin realizado com sucesso!\n");
        sleep(1);
        printf("Bem-vindo(a) de volta, %s!\n", usuario[indice_usuario].nome);
        sleep(1);
        return 1; //1 se deu certo
    } else {
        printf("Senha incorreta!\n");
        printf("Digite qualquer tecla para retornar.\n");
        meu_getch();
        return 0; //0 se errar a senha
    }
}

int main() {
    int escolha1;
    int logado = 0; //controle de login do usuario

    do {
        limparTela();
        printf("\n============================================================\n");
        printf("               Olá! Seja bem-vindo ao Aujuda!\n");
        printf("\n============================================================\n");

        printf("Fazer login (1)\n ");
        printf("Realizar cadastro (2)\n ");
        printf("O que deseja fazer? ");

        scanf("%d", &escolha1);

        while (escolha1 != 1 && escolha1 != 2) {
            printf("Digite outro valor válido:\n ");
            scanf("%d", &escolha1);
        }

        if (escolha1 == 1) {
            logado = login(); // recebe 1 se logou ou 0 se falhou
        } else {
            cadastrarUsuario();
        }
    } while (logado == 0); 

    limparTela();

    int escolha2;
    printf("Cadastrar animal (1)\n ");
    printf("Fazer uma busca (2)\n ");
    printf("O que deseja fazer? ");

    scanf("%d", &escolha2);

    while (escolha2 != 1 && escolha2 != 2) {
        printf("Digite outro valor válido:\n ");
        scanf("%d", &escolha2);
    }
    
    if (escolha2 == 1) {
        cadastrarAnimal();
    } else {
        buscarAnimal();
    }

    return 0;
}
