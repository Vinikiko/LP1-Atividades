#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Astronauta
{
  string cpf;
  string nome;
  int idade;
  bool vivo = true;
  bool disponivel = true;
};
vector<Astronauta> lista_astronauta;

struct Voo
{
  int codigo;
  vector<string> cpfs;
  string estado = "planejado";
};
vector<Voo> lista_voo;

void cadastra_astronauta(string cpf, int idade, string nome)
{
  for (int i = 0; i < lista_astronauta.size(); i++)
  { 
    if (lista_astronauta[i].cpf == cpf)
    {
      cout << "Astronauta ja cadastrado\n";
      return;
    }
  }
  Astronauta temp_a;
  temp_a.cpf = cpf;
  temp_a.idade = idade;
  temp_a.nome = nome;
  lista_astronauta.push_back(temp_a);
}

void cadastra_voo(string codigo)
{
  for (int i = 0; i < lista_voo.size(); i++)
  {
    if (lista_voo[i].codigo == codigo)
    {
      cout << "Voo ja cadastrado\n";
      return;
    }
  }
  Voo temp_v;
    temp_v.codigo = codigo;
    lista_voo.push_back(temp_v);
}

void adiciona_astronauta(string cpf, int codigo)
{
  bool a_encontrado = false;
  bool v_encontrado = false;
  int numA;
  int numV;
  for (int i = 0; i < lista_astronauta.size(); i++)
  { 
    if (lista_astronauta[i].cpf == cpf)
    {
      numA = i;
      a_encontrado = true;
    }
  }
  for (int i = 0; i < lista_voo.size(); i++)
  {
    if (lista_voo[i].codigo == codigo)
    {
      numV = i;
      v_encontrado = true;
    }
  }

  if (a_encontrado == false)
  {
    cout << "Cpf de astronauta não encontrado\n";
    return;
  }
  if (v_encontrado == false)
  {
    cout << "Codigo de voo não encontrado\n";
    return;
  }
  if (lista_voo[numV].estado != "planejado")
  {
    cout << "Voo não planejado\n";
    return;
  }
  if (lista_astronauta[numA].vivo != true)
  {
    cout << "Astronauta não está vivo\n";
    return;
  }
  for (string c : lista_voo[numV].cpfs) 
  {
    if (c == cpf) 
    {
      cout << "Astronauta ja cadastrado no voo\n";
      return;
    }
  }
  lista_voo[numV].cpfs.push_back(cpf);
}

void remove_astronauta(string cpf, int codigo)
{
  bool a_encontrado = false;
  bool v_encontrado = false;
  int numA;
  int numV;
  for (int i = 0; i < lista_astronauta.size(); i++)
  { 
    if (lista_astronauta[i].cpf == cpf)
    {
      numA = i;
      a_encontrado = true;
    }
  }
  for (int i = 0; i < lista_voo.size(); i++)
  {
    if (lista_voo[i].codigo == codigo)
    {
      numV = i;
      v_encontrado = true;
    }
  }

  if (a_encontrado == false)
  {
    cout << "Cpf de astronauta não encontrado\n";
    return;
  }
  if (v_encontrado == false)
  {
    cout << "Código de voo não encontrado\n";
    return;
  }
  if (lista_voo[numV].estado != "planejado")
  {
    cout << "Voo não planejado\n";
    return;
  }
  for (int i = 0; i < lista_voo[numV].cpfs.size(); i++)
  {
    if (lista_voo[numV].cpfs[i] == cpf)
    {
      lista_voo[numV].cpfs.erase(lista_voo[numV].cpfs.begin() + i);
      return;
    }
  }
  cout << "Astronauta não está no voo\n";
}
  













