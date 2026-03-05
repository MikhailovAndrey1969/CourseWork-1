#include <iostream>
#include <fstream>
#include <windows.h>

int ROWS{};					// количество строк
int COLS{};					// количество колонок
char** LIFE{};				// текущее поколение
char** P_LIFE{};			// предыдущее поколение

bool ReadParamFile();		// чтение параметров из файла
bool checkIndex(int, int);	// проверке корректности индексов клетки
int  NextGeneration();		// расчёт следующего поколения
void copyLife();			// копирование текущего поколения в предыдущее
bool cmpLife();				// сравненение текущего и предыдущего поколений
char cellValue(int, int);	// получение значения клетки предыдущего поколения
void delLife(char**);		// удаление объектов

int main() {

	std::setlocale(LC_ALL, "");

	if (!ReadParamFile())
	{
		std::wcout << L"Невозможно прочитать файл настроек";
		return 1;
	}
	
	while (true)
	{	
		
		if (NextGeneration() == 0)
		{
			std::cout << "All cells are dead. Game over";
			return 0;
		} 
		else if (cmpLife())
		{
			std::cout << "The world has stagnated. Game over";
			return 0;
		}

		Sleep(1000);		
	};

	delLife(LIFE);
	delLife(P_LIFE);
	
	return 0;
}

bool ReadParamFile() {

	std::ifstream file("life.ini");

	if (!file.is_open())
		return false;

	char  rows_s[4]{};
	file >> rows_s;
	ROWS = atoi(rows_s);  

	char  cols_s[4]{};
	file >> cols_s;
	COLS = atoi(cols_s);

	LIFE = new char*[ROWS];
	P_LIFE = new char* [ROWS];
	for (int i{}; i < ROWS; ++i)
	{
		LIFE[i] = new char[COLS] {};
		for (int k{}; k < COLS; ++k)
			LIFE[i][k] = '-';

		P_LIFE[i] = new char[COLS] {};
	}
	
	int col{};
	int row{};
	while (!file.eof())
	{
		file >> rows_s;
		row = atoi(rows_s);

		file >> cols_s;
		col = atoi(cols_s);

		if (checkIndex(row,col) )
			LIFE[row][col] = '*';
	}
	
	file.close();

	return true;
}

bool checkIndex(int i, int k) {

	if (i >= 0 && i < ROWS && k >= 0 && k < COLS)
		return true;

	return false;
}

void copyLife() {

	for (int i{}; i < ROWS; ++i)
	{
		for (int k{}; k < COLS; ++k)		
			P_LIFE[i][k] = LIFE[i][k];		
	}
}

char cellValue(int i, int k) {

	if (checkIndex(i, k))
		return P_LIFE[i][k];

	return ' ';
}

int NextGeneration() {
	
	int liveCells{};
	int neighbourCount{};
	static int genNum{};

	if (genNum != 0)
		copyLife();

	for (int i{}; i < ROWS; ++i) {
		for (int k{}; k < COLS; ++k) {

			if (genNum != 0)
			{
				neighbourCount = 0;

				if (cellValue(i - 1, k - 1) == '*')
					++neighbourCount;
				if (cellValue(i - 1, k) == '*')
					++neighbourCount;
				if (cellValue(i - 1, k + 1) == '*')
					++neighbourCount;
				if (cellValue(i, k - 1) == '*')
					++neighbourCount;
				if (cellValue(i, k + 1) == '*')
					++neighbourCount;
				if (cellValue(i + 1, k - 1) == '*')
					++neighbourCount;
				if (cellValue(i + 1, k) == '*')
					++neighbourCount;
				if (cellValue(i + 1, k + 1) == '*')
					++neighbourCount;

				if (LIFE[i][k] == '*' && (neighbourCount < 2 || neighbourCount > 3))
				{
					LIFE[i][k] = '-';
				}
				else if (LIFE[i][k] == '-' && neighbourCount == 3)
				{
					LIFE[i][k] = '*';
				}
			}

			if (LIFE[i][k] == '*')
				++liveCells;
		}
	}

	std::system("cls");

	for (int i{}; i < ROWS; ++i)
	{
		for (int k{}; k < COLS; ++k)
		{
			std::wcout << LIFE[i][k] << " ";
		}
		std::wcout << std::endl;
	}

	std::wcout << "Generation: " << ++genNum << ". Alive Cells: " << liveCells << std::endl;
	
	return liveCells;
}

bool cmpLife() {

	for (int i{}; i < ROWS; ++i)
		for (int k{}; k < COLS; ++k)
			if (P_LIFE[i][k] != LIFE[i][k])
				return false;
	
	return true;
}

void delLife(char** life) {
	
	for (int i{}; i < ROWS; ++i) {
		delete life[i];
	}
	delete[] life;
}
