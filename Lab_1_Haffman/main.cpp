#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void encode(char* file);
void decode();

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

	//Первый проход: считаем кол-во каждых втречающихся в тексте символов 
	double Tab[256] = { 0 };
	int cnt_all_elem = 0;
	char symb;
	while (in.get(symb)) {
		Tab[(unsigned char)symb]++;
		cnt_all_elem++;
	}
	in.close();

	if (cnt_all_elem == 0) return;
	
	//Подсчитываем их частоту, занося в массив rate и сортируем поубыванию.
	//Достаточно отсортировать часть массива до ind_rate, т.к. все остальные символы не встречались
	//и их частоты равны 0.
}

void decode() {

}