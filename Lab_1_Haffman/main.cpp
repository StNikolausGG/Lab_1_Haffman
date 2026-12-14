#include <iostream>
#include <fstream>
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
void FreeTree(Node* root);

int main() {
	cout << "Write path to your file: ";
	char file_in[256];
	cin >> file_in;
	cout << "Write path to your result file: ";
	char file_out[256];
	cin >> file_out;
	system("cls");
	cout << "Your input file: " << file_in << endl;
	cout << "Your output file: " << file_out << endl;
	cout << "Write mode (1 - encode, 2 - decode, else - exit): ";
	int mode = 0;
	cin >> mode;
	switch (mode) {
		case 1: encode(file_in, file_out); break;
		case 2: decode(file_in, file_out); break;
		default: exit(0);
	}
}

void encode(char* Infile, char* OutFile) {
	ifstream in(Infile, ios::binary);
	//Пытаемся открыть файл
	if (!in.is_open()) {
		cout << "Something went wrong...";
		return;
	}

	//Заводим ассоциативную таблицу, где каждому символу соответствует частота его
	//встречаемости в тексте
	map <char, int> Tab;
	char symb;
	while (in.get(symb)) {
		Tab[symb]++;
	}
	in.close();

	if (Tab.empty()) {
		cout << "An empty files is provided, try another file...";
		return;
	}

	//Строим дерево
	Node* root = BuildTree(Tab);
	//На всякий случай очистим вектор code и coding_table
	code.clear();
	coding_table.clear();
	//Строим таблицу кодов, где каждому символу соответствует бинарный код
	BuildTableCode(root);

	//Открываем файлы в бинарном режиме
	ofstream out(OutFile, ios::binary);
	in.open(Infile, ios::binary);

	if (in.is_open() && out.is_open()) {
		//Сначала запишем таблицу символов и их частот в строку
		//Сначала идёт размер таблицы
		int dict_size = Tab.size();
		out.write(reinterpret_cast<char*>(&dict_size), sizeof(int));
		//Затем проходимся итератором по таблице и выписываем в строку символы с частотой 
		for (map<char, int>::iterator i = Tab.begin(); i != Tab.end(); i++) {
			char sym = i->first;
			int freq = i->second;
			out.write(&sym, sizeof(char));
			out.write(reinterpret_cast<char*>(&freq), sizeof(int));
		}

		//Теперь проходим по тексту и кодируем посимвольно
		char c;
		unsigned char buffer = 0;
		int cnt_bit = 0;

		while (in.get(c)) {
			vector<bool> vec = coding_table[(unsigned char)c];
			for (int i = 0; i < vec.size(); i++) {
				buffer = buffer | (vec[i] << (7 - cnt_bit));
				cnt_bit++;
				if (cnt_bit == 8) {
					out.put(buffer);
					buffer = 0;
					cnt_bit = 0;
				}
			}
		}
		//Записываем хвост, если он не пуст, но меньше, чем байт
		if (cnt_bit > 0) {
			out.put(buffer);
		}
		//Также в конце записываем длину хвоста
		unsigned char last_bits = (cnt_bit == 0) ? 8 : cnt_bit;
		out.put(last_bits);
	}

	FreeTree(root);
	in.close();
	out.close();
	//На этом наш out.bin файл готов
	cout << "The operation was successful!" << endl;
}

void decode(char* Infile, char* Outfile) {
	//Читаем файл
	ifstream in(Infile, ios::binary);
	ofstream out(Outfile, ios::binary);
	if (in.is_open() && out.is_open()) {
		//Определяем размер таблицы
		int dict_size = 0;
		in.read(reinterpret_cast<char*>(&dict_size), sizeof(int));
		//Заполняем таблицу
		map<char, int> Tab;
		for (int i = 0; i < dict_size; i++) {
			char sym;
			int freq;
			in.read(&sym, sizeof(char));
			in.read(reinterpret_cast<char*>(&freq), sizeof(int));
			Tab[sym] = freq;
		}
		//Строим дерево
		Node* root = BuildTree(Tab);
		//Устанавливаем указатель на корень, чтобы в последствии ходить по дереву
		Node* ptr;

		//Встаём на последний байт, считываем его и понимаем размер хвоста
		in.seekg(-1, ios::end);
		unsigned char last_bits;
		in.get((char&)last_bits);

		//Встаём на первый байт и считаем размер без хвоста
		in.seekg(0, ios::end);
		int file_size = in.tellg();

		//Пропускаем таблицу частот и встаём на текст
		int header_size = sizeof(int) + dict_size * (sizeof(char) + sizeof(int));
		in.seekg(header_size, ios::beg);

		//Проводим декодирование
		char c;
		ptr = root;
		while (in.get(c)) {
			int bits = 8;
			if (in.tellg() == file_size - 1) {
				bits = last_bits;
			}
			else if (in.tellg() >= file_size) {
				break;
			}

			for (int i = 7; i >= 8 - bits; i--) {
				bool bit = c & (1 << i);

				if (bit) {
					ptr = ptr->right;
				}
				else {
					ptr = ptr->left;
				}
				if (ptr->left == nullptr && ptr->right == nullptr) {
					out.put(ptr->symbol);
					ptr = root;
				}
			}
		}
		FreeTree(root);
	}
	in.close();
	out.close();
	cout << "The operation was successful!" << endl;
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

	if (nodes.size() == 1) {
		Node* leaf = nodes.front();
		Node* parent = new Node();
		parent->left = leaf;
		parent->rate = leaf->rate;
		return parent;
	}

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

void FreeTree(Node* root) {
	if (root == nullptr) return;
	if (root->left != nullptr) {
		FreeTree(root->left);
	}
	if (root->right != nullptr) {
		FreeTree(root->right);
	}
	delete root;
}
