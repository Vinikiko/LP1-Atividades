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

void cadastra_voo(int codigo)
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
        cout << "Astronauta não esta vivo\n";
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
        cout << "Codigo de voo não encontrado\n";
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

    cout << "Astronauta não esta no voo\n";
}

void lanca_voo(int codigo)
{
    bool v_encontrado = false;
    int numV;

    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].codigo == codigo)
        {
            numV = i;
            v_encontrado = true;
        }
    }
    if (v_encontrado == false)
    {
        cout << "Codigo de voo não encontrado\n";
        return;
    }
    if (lista_voo[numV].estado != "planejado")
    {
        cout << "Voo não esta planejado\n";
        return;
    }
    if (lista_voo[numV].cpfs.size() == 0)
    {
        cout << "Voo sem astronautas\n";
        return;
    }

    for (string cpf : lista_voo[numV].cpfs)
    {
        for (int i = 0; i < lista_astronauta.size(); i++)
        {
            if (lista_astronauta[i].cpf == cpf)
            {
                if (lista_astronauta[i].vivo == false)
                {
                    cout << "Astronauta morto no voo\n";
                    return;
                }
                if (lista_astronauta[i].disponivel == false)
                {
                    cout << "Astronauta indisponivel\n";
                    return;
                }
            }
        }
    }
    lista_voo[numV].estado = "em curso";
    for (string cpf : lista_voo[numV].cpfs)
    {
        for (int i = 0; i < lista_astronauta.size(); i++)
        {
            if (lista_astronauta[i].cpf == cpf)
            {
                lista_astronauta[i].disponivel = false;
            }
        }
    }
}

void explode_voo(int codigo)
{
    bool v_encontrado = false;
    int numV;

    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].codigo == codigo)
        {
            numV = i;
            v_encontrado = true;
        }
    }
    if (v_encontrado == false)
    {
        cout << "Codigo de voo não encontrado\n";
        return;
    }
    if (lista_voo[numV].estado != "em curso")
    {
        cout << "Voo não esta em curso\n";
        return;
    }
    lista_voo[numV].estado = "explodiu";
    for (string cpf : lista_voo[numV].cpfs)
    {
        for (int i = 0; i < lista_astronauta.size(); i++)
        {
            if (lista_astronauta[i].cpf == cpf)
            {
                lista_astronauta[i].vivo = false;
                lista_astronauta[i].disponivel = false;
            }
        }
    }
}

void finaliza_voo(int codigo)
{
    bool v_encontrado = false;
    int numV;

    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].codigo == codigo)
        {
            numV = i;
            v_encontrado = true;
        }
    }
    if (v_encontrado == false)
    {
        cout << "Codigo de voo não encontrado\n";
        return;
    }
    if (lista_voo[numV].estado != "em curso")
    {
        cout << "Voo não esta em curso\n";
        return;
    }
    lista_voo[numV].estado = "finalizado";
    for (string cpf : lista_voo[numV].cpfs)
    {
        for (int i = 0; i < lista_astronauta.size(); i++)
        {
            if (lista_astronauta[i].cpf == cpf)
            {
                lista_astronauta[i].disponivel = true;
            }
        }
    }
}

void listar_voos()
{
    cout << "Planejados:\n";

    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].estado == "planejado")
        {
            cout << lista_voo[i].codigo << "\n";
            for (string cpf : lista_voo[i].cpfs)
            {
                for (int j = 0; j < lista_astronauta.size(); j++)
                {
                    if (lista_astronauta[j].cpf == cpf)
                    {
                        cout << lista_astronauta[j].cpf << " " << lista_astronauta[j].nome << "\n";
                    }
                }
            }
        }
    }
  
    cout << "Em curso:\n";
    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].estado == "em curso")
        {
            cout << lista_voo[i].codigo << "\n";
            for (string cpf : lista_voo[i].cpfs)
            {
                for (int j = 0; j < lista_astronauta.size(); j++)
                {
                    if (lista_astronauta[j].cpf == cpf)
                    {
                        cout << lista_astronauta[j].cpf << " " << lista_astronauta[j].nome << "\n";
                    }
                }
            }
        }
    }

    cout << "Finalizados:\n";
    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].estado == "finalizado")
        {
            cout << lista_voo[i].codigo << "\n";
            for (string cpf : lista_voo[i].cpfs)
            {
                for (int j = 0; j < lista_astronauta.size(); j++)
                {
                    if (lista_astronauta[j].cpf == cpf)
                    {
                        cout << lista_astronauta[j].cpf << " " << lista_astronauta[j].nome << "\n";
                    }
                }
            }
        }
    }

    cout << "Explodidos:\n";
    for (int i = 0; i < lista_voo.size(); i++)
    {
        if (lista_voo[i].estado == "explodiu")
        {
            cout << lista_voo[i].codigo << "\n";
            for (string cpf : lista_voo[i].cpfs)
            {
                for (int j = 0; j < lista_astronauta.size(); j++)
                {
                    if (lista_astronauta[j].cpf == cpf)
                    {
                        cout << lista_astronauta[j].cpf << " " << lista_astronauta[j].nome << "\n";
                    }
                }
            }
        }
    }
}

void listar_mortos()
{
    for (int i = 0; i < lista_astronauta.size(); i++)
    {
        if (lista_astronauta[i].vivo == false)
        {
            cout << lista_astronauta[i].cpf << " " << lista_astronauta[i].nome << "\n";
            cout << "Voos: ";
            for (int j = 0; j < lista_voo.size(); j++)
            {
                if (lista_voo[j].estado != "planejado")
                {
                    for (string cpf : lista_voo[j].cpfs)
                    {
                        if (cpf == lista_astronauta[i].cpf)
                        {
                            cout << lista_voo[j].codigo << " ";
                        }
                    }
                }
            }
            cout << "\n";
        }
    }
}

int main()
{
    string comando;
    while (cin >> comando)
    {
        if (comando == "FIM")
        {
            break;
        }
        else if (comando == "CADASTRAR_ASTRONAUTA")
        {
            string cpf;
            string nome;
            int idade;
            cin >> cpf >> idade;
            getline(cin >> ws, nome);
            cadastra_astronauta(cpf, idade, nome);
        }
        else if (comando == "CADASTRAR_VOO")
        {
            int codigo;
            cin >> codigo;
            cadastra_voo(codigo);
        }

        else if (comando == "ADICIONAR_ASTRONAUTA")
        {
            string cpf;
            int codigo;
            cin >> cpf >> codigo;
            adiciona_astronauta(cpf, codigo);
        }
        else if (comando == "REMOVER_ASTRONAUTA")
        {
            string cpf;
            int codigo;

            cin >> cpf >> codigo;

            remove_astronauta(cpf, codigo);
        }
        else if (comando == "LANCAR_VOO")
        {
            int codigo;
            cin >> codigo;
            lanca_voo(codigo);
        }
        else if (comando == "EXPLODIR_VOO")
        {
            int codigo;
            cin >> codigo;
            explode_voo(codigo);
        }
        else if (comando == "FINALIZAR_VOO")
        {
            int codigo;
            cin >> codigo;
            finaliza_voo(codigo);
        }
        else if (comando == "LISTAR_VOOS")
        {
            listar_voos();
        }
        else if (comando == "LISTAR_MORTOS")
        {
            listar_mortos();
        }
    }
    return 0;
}
