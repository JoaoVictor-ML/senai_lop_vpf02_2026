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
	printf("%d clientes são homens", conth);
	printf("%d clientes são mulheres", contm);
	getch();
}