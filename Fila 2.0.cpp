//Nome: João Victor Lima Venceslau

#include <iostream>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <clocale>

using namespace std;

#define MAX 10

struct Fila
{
	int ini;
	int fim;
	int nos[MAX];
};

struct Guiche
{
	int id;
	Fila *senhasAtendidas;
	Guiche *prox;
};

Fila* init()
{
	Fila *f = new Fila;
	f->ini = 0;
	f->fim = 0;
	return f;
}

int isEmpty(Fila *f)
{
	return (f->ini == f->fim);
}

int incrementa(int i)
{
	return (i == MAX - 1 ? 0 : i + 1);
}

int count(Fila *f)
{
	int k = 0;
	int i = f->ini;

	while(i != f->fim)
	{
		k++;
		i = incrementa(i);
	}

	return k;
}

void print(Fila *f)
{
	int i = f->ini;

	while(i != f->fim)
	{
		cout << f->nos[i] << endl;
		i = incrementa(i);
	}
}

int enqueue(Fila *f, int v)
{
	if(incrementa(f->fim) != f->ini)
	{
		f->nos[f->fim] = v;
		f->fim = incrementa(f->fim);
		return 1;
	}

	return 0;
}

int dequeue(Fila *f)
{
	if(isEmpty(f))
		return -1;

	int valor = f->nos[f->ini];
	f->ini = incrementa(f->ini);

	return valor;
}

void freeFila(Fila *f)
{
	delete f;
}



Guiche* criarGuiche(int id)
{
	Guiche *novo = new Guiche;

	novo->id = id;
	novo->senhasAtendidas = init();
	novo->prox = NULL;

	return novo;
}

void inserirGuiche(Guiche *&lista, int id)
{
	Guiche *novo = criarGuiche(id);

	if(lista == NULL)
	{
		lista = novo;
		return;
	}

	Guiche *aux = lista;

	while(aux->prox != NULL)
		aux = aux->prox;

	aux->prox = novo;
}

Guiche* buscarGuiche(Guiche *lista, int id)
{
	Guiche *aux = lista;

	while(aux != NULL)
	{
		if(aux->id == id)
			return aux;

		aux = aux->prox;
	}

	return NULL;
}

int contarGuiches(Guiche *lista)
{
	int cont = 0;

	while(lista != NULL)
	{
		cont++;
		lista = lista->prox;
	}

	return cont;
}

void liberarGuiches(Guiche *lista)
{
	Guiche *aux;

	while(lista != NULL)
	{
		aux = lista;
		lista = lista->prox;

		freeFila(aux->senhasAtendidas);
		delete aux;
	}
}

int totalSenhasAtendidas(Guiche *lista)
{
	int total = 0;

	while(lista != NULL)
	{
		total += count(lista->senhasAtendidas);
		lista = lista->prox;
	}

	return total;
}


int main()
{
	setlocale(LC_ALL, "Portuguese_Brazil.1252");

	Fila *senhasGeradas = init();

	Guiche *listaGuiches = NULL;

	int escolha;
	int controleSenha = 0;

	while(true)
	{
		system("cls");

		cout << "==================================" << endl;
		cout << "SISTEMA DE ATENDIMENTO 2.0" << endl;
		cout << "==================================" << endl;

		cout << "Senhas aguardando atendimento: "
			 << count(senhasGeradas) << endl;

		cout << "Guiches abertos: "
			 << contarGuiches(listaGuiches) << endl << endl;

		cout << "0. Sair" << endl;
		cout << "1. Gerar senha" << endl;
		cout << "2. Abrir guiche" << endl;
		cout << "3. Realizar atendimento" << endl;
		cout << "4. Listar senhas atendidas" << endl;

		cout << "\nOpcao: ";
		cin >> escolha;

		switch(escolha)
		{
		case 0:
		{
			if(!isEmpty(senhasGeradas))
			{
				cout << "\nAinda existem senhas aguardando atendimento!"
					 << endl;

				cout << "Pressione qualquer tecla...";
				_getch();
			}
			else
			{

				cout << "\nTotal de senhas atendidas: "
					 << totalSenhasAtendidas(listaGuiches)
					 << endl;

				liberarGuiches(listaGuiches);
				freeFila(senhasGeradas);

				cout << "\nEncerrando programa..." << endl;
				return 0;
			}

			break;
		}

		case 1:
		{
			if(count(senhasGeradas) >= MAX - 1)
			{
				cout << "\nFila cheia!" << endl;
			}
			else
			{
				controleSenha++;

				enqueue(senhasGeradas, controleSenha);

				cout << "\nSenha "
					 << controleSenha
					 << " gerada com sucesso!"
					 << endl;
			}

			cout << "\nPressione qualquer tecla...";
			_getch();

			break;
		}

		case 2:
		{
			int id;

			cout << "\nDigite o ID do guiche: ";
			cin >> id;

			if(buscarGuiche(listaGuiches, id) != NULL)
			{
				cout << "\nGuiche ja existe!" << endl;
			}
			else
			{
				inserirGuiche(listaGuiches, id);

				cout << "\nGuiche "
					 << id
					 << " aberto com sucesso!"
					 << endl;
			}

			cout << "\nPressione qualquer tecla...";
			_getch();

			break;
		}

		case 3:
		{
			if(isEmpty(senhasGeradas))
			{
				cout << "\nNao existem senhas aguardando atendimento!"
					 << endl;

				cout << "\nPressione qualquer tecla...";
				_getch();
				break;
			}

			int id;

			cout << "\nDigite o ID do guiche: ";
			cin >> id;

			Guiche *g = buscarGuiche(listaGuiches, id);

			if(g == NULL)
			{
				cout << "\nGuiche nao encontrado!" << endl;
			}
			else
			{
				int senha = dequeue(senhasGeradas);

				enqueue(g->senhasAtendidas, senha);

				cout << "\nGuiche "
					 << id
					 << " atendeu a senha "
					 << senha
					 << endl;
			}

			cout << "\nPressione qualquer tecla...";
			_getch();

			break;
		}

		case 4:
		{
			int id;

			cout << "\nDigite o ID do guiche: ";
			cin >> id;

			Guiche *g = buscarGuiche(listaGuiches, id);

			if(g == NULL)
			{
				cout << "\nGuiche nao encontrado!" << endl;
			}
			else
			{
				cout << "\nSenhas atendidas pelo guiche "
					 << id
					 << ":\n\n";

				if(isEmpty(g->senhasAtendidas))
				{
					cout << "Nenhuma senha atendida." << endl;
				}
				else
				{
					print(g->senhasAtendidas);
				}
			}

			cout << "\nPressione qualquer tecla...";
			_getch();

			break;
		}

		default:
		{
			cout << "\nOpcao invalida!" << endl;

			cout << "\nPressione qualquer tecla...";
			_getch();
		}
		}
	}

	return 0;
}
