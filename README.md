# VPF 02 - Lógica de Programação
Verificação Prática Formativa 02

## Contextualização
Você faz parte de uma equipe de desenvolvimento de software e foi designado para criar automações nos processos manuais e análise de dados. Foi designado a um projeto e precisa resolver o desafio proposto, a tabela a seguir apresenta os desafios propostos para cada aluno.
## Desafio 2
O arquivo a seguir contém dados de clientes. Você deve criar um programa em C que leia o arquivo, processe os dados e gere um relatório resumido dos clientes.

clientes.csv

```` C
Nome,Idade,Sexo
João da Silva,30,M
Maria Oliveira,25,F
Pedro Santos,35,M
Ana Costa,28,F
Carlos Lima,40,M
Maria Lima,40,F
Irene Lima,40,F
````
O programa deve ler os dados dos clientes, armazená-los em uma estrutura e exibir um relatório formatado na tela, mostrando o nome, a idade e o sexo de cada cliente, contar o total de clientes e calcular a média de idade dos clientes, contar quantos são do sexo 'M' e quantos são do sexo 'F', também a média de idade por sexo.

## Código para gerar tabela de dados
```` C
#include <stdio.h>
#include <windows.h>

struct Cliente{
	char nome[50];
	int idade;
	char sexo;
};

void main(){
	SetConsoleOutputCP(CP_UTF8);
	
	struct Cliente clientes[7] = {
		{"João da Silva", 30, "M"},
		{"Maria Oliveira", 25, "F"},
		{"Pedro Santos", 35, "M"},
		{"Ana Costa", 28, "F"},
		{"Carlos Lima", 40, "M"},
		{"Maria Lima", 40, "F"},
		{"Irene Lima", 40, "F"}
	};
	
	FILE *arquivo = fopen("clientes.csv","w");
	
	if(arquivo == NULL){
		printf("Erro ao gravar arquivo\n");
		return 0;
	}
	
	fprintf(arquivo,"Nome,Idade,sexo\n");
	
	for(int i = 0; i < 7; i++){
		fprintf(arquivo,"%s, %d, %c\n",clientes[i].nome, clientes[i].idade, clientes[i].sexo);
	}
	
	fclose(arquivo);
	printf("Arquivo criado com sucesso.");
	
	getch();
}
````

## Código para gerar relatórios
```` C
#include <stdio.h>
#include <windows.h>
#include <string.h>

#define MAX_LETRAS 100
#define MAX_LINHAS 50

struct Cliente{
	char nome[50];
	int idade;
	char sexo[2];
};

void main(){
	SetConsoleOutputCP(CP_UTF8);
	int qtdLinhas = 0;
	struct Cliente clientes[MAX_LINHAS];
	FILE *arquivo = fopen("clientes.csv","r");
	if(arquivo == NULL){
		printf("Arquivo não encontrado.\n");
		getch();
		return 0;
	}
	char linha[MAX_LETRAS];
	while(fgets(linha,sizeof(linha),arquivo) != NULL && qtdLinhas < MAX_LINHAS){
		linha[strcspn(linha,"\n")] = '\0';
		qtdLinhas++;
		
		if(qtdLinhas > 1){
			sscanf(linha,"%49[^,],%d, %1s\n",
			clientes[qtdLinhas - 2].nome,
			&clientes[qtdLinhas - 2].idade,
			clientes[qtdLinhas - 2].sexo
			);
		}
	}
	fclose(arquivo);
	
	double mediah = 0;
	double mediam = 0;
	
	double somah = 0;
	double somam = 0;
	
	int conth = 0;
	int contm = 0;
	
	printf("Nome\tIdade\tSexo\n");
	for(int i = 0; i < qtdLinhas - 1; i++){
		printf("%s\t%d\t%s\n",clientes[i].nome, clientes[i].idade, clientes[i].sexo);
		if(strcmp(clientes[i].sexo, "M") == 0){
			somah += clientes[i].idade;
			conth++;
		}else{
			somam += clientes[i].idade;
			contm++;
		}
	}
	
	mediah = somah / conth ;
	mediam = somam / contm ;
	
	printf("\nForam analizados %d clientes\n", qtdLinhas - 1);
	printf("A média de idade dos clientes do sexo masculino é %.1f anos\n", mediah);
	printf("A média de idade dos clientes do sexo feminino é %.1f anos\n", mediam);
	printf("%d clientes são homens\n", conth);
	printf("%d clientes são mulheres\n", contm);
	getch();
}
````
