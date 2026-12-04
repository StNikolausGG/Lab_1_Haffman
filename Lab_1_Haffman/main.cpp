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
	fstream in;
	in.open(file);
	if (!in.is_open())
	{
		cout << "Something went wrong...";
		return;
	}

	int Tab[256] = { 0 };
	char symb;
	while (in.get(symb)) {
		Tab[(unsigned char)symb]++;
	}
	in.close();
}

void decode() {

}