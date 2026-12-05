#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <vector>

using namespace std;

void encode(char* file);

struct Node {
	char symbol;
	int rate;
	Node* left;
	Node* right;

	Node() {
		left = nullptr;
		right = nullptr;
		rate = 0;
		symbol;
	}

	//Конструктор необходимый для построения узла из двух предшественников.
	Node(Node* Left, Node* Right) {
		left = Left;
		right = Right;
		rate = Left->rate + Right->rate;
		symbol;
	}
};

struct Node_Compare {
	bool operator()(Node* l, Node* r) {
		return l->rate < r->rate;
	}
};

vector<bool> code; //Создаём массив нулей и единиц для хранения кода символа
map<unsigned char, vector<bool> > coding_table; //Создаём ассоциативный массив: символу в соответствии ставится код

void BuildTableCode(Node* root) {
	//Итеративно осуществляем обход дерева, до тех пор пока не найдём узел, у которого поля left и right пустые,
	//значит мы нашли узел с символом, и ему в соответствие ставим код, который накопился. После этого из массива 0 и 1
	//выбрасываем последний символ и пытаемся продолжить поиск элементов с более длинным кодом.
	if (root->left != NULL)
	{
		code.push_back(0);
		BuildTableCode(root->left);
		code.pop_back();
	}

	if (root->right != NULL)
	{
		code.push_back(1);
		BuildTableCode(root->right);
		code.pop_back();
	}

	if (root->left == NULL && root->right == NULL) coding_table[unsigned(root->symbol)] = code;
}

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
		Tab[unsigned char(symb)]++;
	}
	in.close();
	
	if (Tab.empty()) {
		cout << "An empty files is provided, try another file...";
		return;
	}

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

	Node* root = nodes.front(); //Построили дерево с корнем root. Движение влево - 0, в право - 1.
	BuildTableCode(root); //Строим соответствия букв и двоичному набору символов
	
	fstream out;
	in.open("C:\\Users\\kolya\\Desktop\\test.txt");
	out.open("C:\\Users\\kolya\\Desktop\\out.txt");
	if (out.is_open()) {
		int cnt_byte = 0;
		char buffer = 0;
		while (!in.eof()) {
			char c;
			in >> c;
			vector<bool> vec = coding_table[unsigned char(c)];
			for (int i = 0; i < vec.size(); i++) {
				buffer = buffer | vec[i] << (7 - cnt_byte);
				cnt_byte++;
				if (cnt_byte == 8) {
					cnt_byte = 0;
					out << buffer;
					buffer = 0;
				}
			}
		}
	}
	out.close();
	in.close();
	cout << "success!";
}


void decode() {

}
