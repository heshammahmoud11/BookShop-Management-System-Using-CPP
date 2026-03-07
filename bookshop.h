#pragma once

//#ifndef BOOKSHOP_H
#define BOOKSHOP_H

#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<iomanip>
#include<cstdlib>
#include<limits>
#include<ctime>

using namespace std;

const string bookFile = "bookshop.txt";


struct stBookshop
{
    string bookId;
    string title;
    string author;
    string genre;
    double price;
    int stock;
    bool mark4delete = false;
};

enum enTransactionOptions
{
    eSellBook = 1, eRestockBook = 2,
    eShowBookRestock = 3, eBack2MainMenu = 4
};
enum enMainMenuOperations
{
    eShowAllBooks = 1, eAddBook = 2 ,
    eDeleteBook = 3, eUpdateBook = 4,
    eFindBook = 5, eTransaction = 6,
    eExit = 7
};

void showMainMenu();
vector<string> splitString(string str, string delim = "#//#");
stBookshop convertLine2Record(string str, string delim = "#//#"); 
string convertRecord2Line(stBookshop bookshop, string delim = "#//#"); 

void saveLine_N_File(string fileName, string line);
bool checkExistByBookID(string bookId, string bookFile);

void printBookCard(stBookshop shop); 
void add_1_bookInFile();
void addAllBooks(); 

vector<stBookshop> loadDataFromFile(string fileName); 
void print_1_BookData(stBookshop shop); 
void showAllBooksScreen();

string readBookId();
bool findBookByID(string bookId, vector<stBookshop> vBook, stBookshop & shop);
bool markBook4Delete(string bookId, vector<stBookshop> & vBook); 
void deleteBookFromFile(string bookId, vector<stBookshop>& vBook);

vector<stBookshop> saveDataInFile(string fileName, vector<stBookshop> vBook); 
void showDeleteBookScreen();

void showUpdateBookScreen();
void updateBookDataById(string bookId, vector<stBookshop> & vBook); 
stBookshop readBookData4Update(string bookId); 

void showFindBookScreen();

void showTransactionMenu();
void printSaleReceipt(short numCopy, stBookshop shop, short stockAfter);
short getBookQuantity4Sale(); 

string getTime(); 
string getDate();

void saleBook(short copyNum, string bookId, vector<stBookshop> &vBook);
void showSellBookScreen(); 

void restockBook(short bookNum, string bookId, vector<stBookshop> &vBook); 
void showRestockBookScreen();

void showBooksScreen(); 
void print_1_bookStock(stBookshop shop); 

void goBack2TransactionMenu();
void goBack2MainMenu();


void showExitScreen(); 
//#endif