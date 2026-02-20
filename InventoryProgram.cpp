#include <iostream>
#include <fstream>
#include <limits>
using namespace std;

void showState(fstream& file);
void newData(fstream& file);
void showData(fstream& file, int& index);
void changeData(fstream& file, int& index);
void deleteData(fstream& file, int& index);
void failedFile(fstream& file, const string& name);
void findRecord(fstream& file, int& index);
void recordNames(fstream& file);

struct InventoryData {
	char name[50];
	char description[200];
	int quantity;
	double wholesalePrice;
	double retailPrice;
	char dateAdded[20];
};

int main() {
	int input;
	int index;
	const string fileName = "inventory.dat";

	fstream file(fileName, ios::in | ios::out | ios::binary);

	failedFile(file, fileName);

	do {
		cout << "Choose the desired goal:\n";
		cout << "1. Add data\n";
		cout << "2. View data\n";
		cout << "3. Change existing data\n";
		cout << "0. Exit program\n\n";

		cin >> input;

		switch(input) {
		case 1:
			newData(file);
			break;
		case 2:
			showData(file, index);
			break;
		case 3:
			changeData(file, index);
			break;
		case 0:
			break;
		default:
			cout << "Invalid input.\n";
		}
	}
	while (input != 0);

	file.close();

	return 0;
}

void showState(fstream& file) {
	cout << "File status: \n";
	cout << "good: " << file.good() << endl;
	cout << "eof: " << file.eof() << endl;
	cout << "fail: " << file.fail() << endl;
	cout << "bad: " << file.bad() << endl;
}

void newData(fstream& file) {
	InventoryData item;

	cout << "Name:\n";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.getline(item.name, 50);

	cout << "Short description:\n";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.getline(item.description, 200);

	cout << "Quantity:\n";
	cin >> item.quantity;

	cout << "Wholesale price:\n";
	cin >> item.wholesalePrice;

	cout << "Retail price:\n";
	cin >> item.retailPrice;

	cout << "Date added:\n";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.getline(item.dateAdded, 20);

	file.clear();
	file.seekp(0L, ios::end);
	file.write(reinterpret_cast<char *>(&item), sizeof(item));
}

void showData(fstream& file, int& index) {
	InventoryData item;

	recordNames(file);

	findRecord(file, index);

	file.read(reinterpret_cast<char *>(&item), sizeof(item));
	cout << "Name: " << item.name << endl;
	cout << "Short description: " << item.description << endl;
	cout << "Quantity: " << item.quantity << endl;
	cout << "Wholesale price: $" << item.wholesalePrice << endl;
	cout << "Retail price: $" << item.retailPrice << endl;
	cout << "Date added: " << item.dateAdded << '\n' << endl;
}

void changeData(fstream& file, int& index) {
	InventoryData item;
	int input;

	recordNames(file);

	findRecord(file, index);

	file.read(reinterpret_cast<char *>(&item), sizeof(item));
	cout << "Name: " << item.name << endl;
	cout << "Short description: " << item.description << endl;
	cout << "Quantity: " << item.quantity << endl;
	cout << "Wholesale price: $" << item.wholesalePrice << endl;
	cout << "Retail price: $" << item.retailPrice << endl;
	cout << "Date added: " << item.dateAdded << '\n' << endl;

	cout << "Which field to edit?" << endl;
	cout << "1. Name\n";
	cout << "2. Description\n";
	cout << "3. Quantity\n";
	cout << "4. Wholesale Price\n";
	cout << "5. Retail Price\n";
	cout << "6. Date\n";
	cout << "0. Exit\n\n";

	cin >> input;

	switch(input) {
		case 1:
			cout << "Name:\n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.getline(item.name, 50);
			break;
		case 2:
			cout << "Short description:\n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.getline(item.description, 200);
			break;
		case 3:
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Quantity:\n";
			cin >> item.quantity;
			break;
		case 4:
			cout << "Wholesale price:\n";
			cin >> item.wholesalePrice;
			break;
		case 5:
			cout << "Retail price:\n";
			cin >> item.retailPrice;
			break;
		case 6:
			cout << "Date added:\n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.getline(item.dateAdded, 20);
			break;
		case 0:
			break;
		default:
			cout << "Invalid input.\n" << endl;
	}

	file.seekp((index - 1) * sizeof(item), ios::beg);
	file.write(reinterpret_cast<char*>(&item), sizeof(item));

	file.write(reinterpret_cast<char *>(&item), sizeof(item));
}

void deleteData(fstream& file, int& index) {
	InventoryData item;

	recordNames(file);

	cout << "Which record would you like to delete?" << endl;
	cin >> index;

	long pos = (index - 1) * sizeof(item);

	//needs code
}

void failedFile(fstream& file, const string& name) {
	if(!file) {
		file.clear();

		file.open(name, ios::out | ios::binary);
		file.close();
		file.open(name, ios::in | ios::out | ios::binary);
	}

	showState(file);
}

void findRecord(fstream& file, int& index) {
	InventoryData item;

	cout << "Which record would you like to see?" << endl;
	cin >> index;

	long pos = (index - 1) * sizeof(item);

	file.clear();
	file.seekg(pos, ios::beg);
	file.seekp(pos, ios::beg);
}

void recordNames(fstream& file) {
	InventoryData item;
	int index = 1;

	file.clear();
	file.seekg(0L, ios::beg);

	cout << "Records:\n";

	while(file.read(reinterpret_cast<char *>(&item), sizeof(item))) {
			cout << index << ". " << item.name << endl;
			index++;
		}
	}
