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

	Node() {
		left = nullptr;
		right = nullptr;
		rate = 0;
		symbol = -1;
	}

	//Конструктор необходимый для построения узла из двух предшественников.
	Node(Node* Left, Node* Right) {
		left = Left;
		right = Right;
		rate = Left->rate + Right->rate;
		symbol = -1;
	}
};

struct Node_Compare {
	bool operator()(Node* l, Node* r) {
		return l->rate < r->rate;
	}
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
	//по принципу символ:значение.

	map <unsigned char, int> Tab;
	char symb;
	while (in.get(symb)) {
		Tab[symb]++;
	}
	in.close();

	//Создаём листья дерева, в которых будут содержаться символ и его частота.

	list<Node*> nodes;
	map <unsigned char, int>::iterator i;
	for (i = Tab.begin(); i != Tab.end(); i++) {
		Node *node = new Node;
		node->symbol = i->first;
		node->rate = i->second;
		nodes.push_back(node);
	}

	//Сейчас будем объединять объединять листы, создавая для них узлы согласно 4 лекции предпоследнему слайду:
	//создаём узел, частота которого является суммой двух узлов с наименьшими частотами и сортируем наш список,
	//чтобы повторить описанные выше шаги для построения дерева кодов.

	while (nodes.size() != 1) {
		nodes.sort(Node_Compare()); //Сортируем по частоте встречаемости
		Node *PrevLeft = nodes.front(); //Делаем элемент первым в списке
		nodes.pop_front(); //Достаём
		Node *PrevRight = nodes.front(); //Делаем элемент первым в списке
		nodes.pop_front(); //Достаём

		Node *Next = new Node(PrevLeft, PrevRight); //Создаём узел, указывающий на левый и правый предыдущие узлы и
		//хранящий частоту в виде суммы.
		nodes.push_back(Next); //Добавляем в конец списка.
	}

	Node* root = nodes.front();
}

void decode() {

}