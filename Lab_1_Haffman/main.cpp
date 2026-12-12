#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <vector>

using namespace std;

void encode(char* Infile, char* Outfile);
void decode(char* Infile, char* Outfile);
vector<bool> code; //Создаём массив нулей и единиц для хранения кода символа
map<unsigned char, vector<bool> > coding_table; //Создаём ассоциативный массив: символу в соответствии ставится код

struct Node {
	char symbol;
	int rate;
	Node* left;
	Node* right;

	Node() {
		left = nullptr;
		right = nullptr;
		rate = 0;
		symbol = 0;
	}

	//Конструктор необходимый для построения узла из двух предшественников.
	Node(Node* Left, Node* Right) {
		left = Left;
		right = Right;
		rate = Left->rate + Right->rate;
		symbol = 0;
	}
};

struct Node_Compare {
	bool operator()(Node* l, Node* r) {
		return l->rate < r->rate;
	}
};

void BuildTableCode(Node* root);
Node* BuildTree(map <char, int> Tab);

int main() {
	char file_in[] = "C:\\Users\\kolya\\Desktop\\test.txt";
	char file_out[] = "C:\\Users\\kolya\\Desktop\\out.bin";
	char file_res[] = "C:\\Users\\kolya\\Desktop\\result.txt";
	encode(file_in, file_out);
	//decode(file_out, file_res);
}

void encode(char* Infile, char* OutFile) {
	//Читаем файл
	fstream in;
	in.open(Infile);
	if (!in.is_open())
	{
		cout << "Something went wrong...";
		return;
	}

	//Первый проход: считаем кол-во каждых втречающихся в тексте символов и заносим в ассоциативный массив
	//по принципу символ:значение.

	map <char, int> Tab;
	char symb;
	while (in.get(symb)) {
		Tab[char(symb)]++;
	}
	in.close();
	
	if (Tab.empty()) {
		cout << "An empty files is provided, try another file...";
		return;
	}

	Node* root = BuildTree(Tab); //Строим бинарное дерево для определения кодов
	BuildTableCode(root); //Строим соответствия букв и двоичному набору символов

	//Записываем результат в output файл
	fstream out;
	in.open(Infile);
	out.open(OutFile);
	if (in.is_open() && out.is_open()) {
		map<char, int>::iterator i;
		for (i = Tab.begin(); i != Tab.end(); i++) {
			out.put(i->first);
			out.put(i->second);
			out.put(' ');
		}
		out.put('\n');

		char c;
		char buffer = 0;
		int cnt_bit = 0;
		while (in.get(c)) {
			vector<bool> vec = coding_table[c];
			for (int i = 0; i < vec.size(); i++) {
				buffer = buffer | vec[i] << (7 - cnt_bit);
				cnt_bit++;
				if (cnt_bit == 8) {
					out << buffer;
					buffer = 0;
					cnt_bit = 0;
				}
			}
		}
		if (cnt_bit) {
			out << buffer;
		}
		out.put(cnt_bit);
	}

	//Освобождаем память
	delete[] root;
	in.close();
	out.close();

	cout << "success!" << endl;
}

void decode(char* Infile, char* Outfile) {
	fstream in;
	fstream out;
	in.open(Infile);
	out.open(Outfile);
	if (in.is_open() && out.is_open()) {
		char c;
		in.get(c);
		map <char, int> Tab;
		while (c != '\n') {
			char temp = c;
			in.get(c);
			int rate = c - '0';
			Tab[c] = rate;
			in.get(c);
		}
		map <char, int>::iterator i;
		for (i = Tab.begin(); i != Tab.end(); i++) {
			cout << i->first << " " << i->second << endl;
		}

		Node* root = BuildTree(Tab);
		Node* ptr = root;
		int bits = 0;

		in.get(c);
		while (!in.eof()) {
			bool current = c & (1 << (7 - bits));
			if (current) {
				ptr = ptr->right;
			}
			else {
				ptr = ptr->left;
			}
			if (ptr->left == nullptr && ptr->right == nullptr) {
				out.put(ptr->symbol);
				//ptr = root;
			}
			bits++;
			if (bits == 8) {
				in.get(c);
				bits = 0;
			}
		}
	}
	in.close();
	out.close();
}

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

Node* BuildTree(map <char, int> Tab) {
	//Создаём листья дерева, в которых будут содержаться символ и его частота.

	list<Node*> nodes;
	map <char, int>::iterator i;
	for (i = Tab.begin(); i != Tab.end(); i++) {
		Node* node = new Node;
		node->symbol = i->first;
		node->rate = i->second;
		nodes.push_back(node);
	}

	//Сейчас будем объединять объединять листы, создавая для них узлы согласно 4 лекции предпоследнему слайду:
	//создаём узел, частота которого является суммой двух узлов с наименьшими частотами и сортируем наш список,
	//чтобы повторить описанные выше шаги для построения дерева кодов.

	while (nodes.size() != 1) {
		nodes.sort(Node_Compare()); //Сортируем по частоте встречаемости
		Node* PrevLeft = nodes.front(); //Делаем элемент первым в списке
		nodes.pop_front(); //Достаём
		Node* PrevRight = nodes.front(); //Делаем элемент первым в списке
		nodes.pop_front(); //Достаём

		Node* Next = new Node(PrevLeft, PrevRight); //Создаём узел, указывающий на левый и правый предыдущие узлы и
		//хранящий частоту в виде суммы.
		nodes.push_back(Next); //Добавляем в конец списка.
	}

	Node* root = nodes.front(); //Построили дерево с корнем root. Движение влево - 0, в право - 1.
	return root;
}
