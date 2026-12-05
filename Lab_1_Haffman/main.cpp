#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>

using namespace std;

void encode(char* file);
void decode();

struct Node {
	char symbol;
	int rate;
	Node* left;
	Node* right;
};

int main() {
	char file[] = "C:\\Users\\kolya\\Desktop\\test.txt";
	encode(file);
}

void encode(char* file) {
	//Читаем файл
	fstream in;
	in.open(file);
	if (!in.is_open())
	{
		cout << "Something went wrong...";
		return;
	}

	//Первый проход: считаем кол-во каждых втречающихся в тексте символов и заносим в ассоциативный массив
	//по принципу символ:значение

	map <unsigned char, int> Tab;
	char symb;
	while (in.get(symb)) {
		Tab[symb]++;
	}
	in.close();

	//Создаём листья дерева, в которых будут содержаться символ и его частота

	list<Node*> nodes;
	map <unsigned char, int>::iterator i;
	for (i = Tab.begin(); i != Tab.end(); i++) {
		Node *node = new Node();
		node->symbol = i->first;
		node->rate = i->second;
		nodes.push_back(node);
	}
}

void decode() {

}