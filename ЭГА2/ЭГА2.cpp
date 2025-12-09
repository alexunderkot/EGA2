#include <iostream>
#include <ctime>
#include <vector>
#include <variant>
#include <algorithm>
#include <random>

using namespace std;

vector<vector<variant<int, string>>> ter;
string maxs = "";
int maxa = 0;

string bin(int a)
{
	if (a == 0) return "00000";
	string out;
		
	while (a > 0)
	{
		out += a % 2 == 0 ? '0' : '1';
		a /= 2;
	} 
	while (out.length() < 5)
	{
		out.push_back('0');
	}
	reverse(begin(out), end(out));

	return out;
}

void land(int a, string b)
{
	int i=0;
	vector <int> val;
	vector<variant<int, string>> row;
	mt19937 gen(rand());

	for (i; i < 32; i++)
	{
		val.push_back(i);
	}
	shuffle(val.begin(), val.end(), gen);

	for (i = 0; i < 32; i++)
	{
		row.clear();
		row.push_back(i);
		row.push_back(bin(val[i]));
		ter.push_back(row);
	}
}

bool check(string compWith, string comp)
{
	int fl = 0;
	for (int i = 0; i < comp.length(); i++)
	{
		if (comp[i] != compWith[i])	fl++;
	}

	return fl != 1 ? false : true;
}

void print(vector<vector<variant<int, string>>> obj)
{
	cout << "Neibourhood: ";
	for (int i = 0; i < obj.size(); i++)
	{
		cout << get<int>(obj[i][0]) << " " << get<string>(obj[i][1]) << '\t';
	}
	cout << endl;
}

int n;

void defMax(int j)
{
	vector<vector<variant<int, string>>> comp;
	vector<variant<int, string>> row;

	for (int i = 0; i < 32; i++)
	{
		if (check(get<string>(ter[i][1]), maxs))
		{
			row.clear();
			row.push_back(get<int>(ter[i][0]));
			row.push_back(get<string>(ter[i][1]));
			comp.push_back(row);
		}
	}


	vector <int> val;
	mt19937 gen(rand());

	for (int i = 0; i < comp.size(); i++)
	{
		val.push_back(i);
	}
	shuffle(val.begin(), val.end(), gen);

	for (int i = comp.size() - 1; i >= 0; i--)
	{
		if (j > n || comp.empty()) return;

		while (val[i] >= comp.size())
		{
			val[i]--;
		}
			cout << j << '\t' << maxa << '\t' << maxs << '\t' << get<int>(comp[val[i]][0]) << '\t';
			print(comp);

			if (maxa < get<int>(comp[val[i]][0]))
			{
				maxa = get<int>(comp[val[i]][0]);
				maxs = get<string>(comp[val[i]][1]);
				cout << "\nMax has been changed!\n";
				j++;
				defMax(j);
				break;
			}
		comp.erase(comp.begin() + val[i]);
		val.erase(val.begin() + i);
		j++;
	}
}

int main()
{
	srand(time(NULL));

	int i; // l=5

	land(rand(), bin(rand()));

	cout << "Enter n: ";
	cin >> n;

	for (i = 0; i < 32; i++)
	{
		cout << get<int>(ter[i][0]) << '\t' << get<string>(ter[i][1]) << '\n';
	}

	i = rand() % 32;
	maxa = get<int>(ter[i][0]);
	maxs = get<string>(ter[i][1]);
	defMax(0);

	cout << "Result: " << maxa << '\t' << maxs << endl;
}