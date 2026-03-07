#include"bookshop.h"


bool checkExistByBookID(string bookId, string bookFile)
{
    fstream myFile;
    myFile.open(bookFile, ios::in); // Read Only

    if(myFile.is_open())
    {
        stBookshop shop ;
        string line;
        while(getline(myFile, line))
        {
            shop = convertLine2Record(line,  "#//#");
            if(bookId == shop.bookId)
            {
                myFile.close();
                return true;
            }
        }
    }

    return false;
}

void saveLine_N_File(string fileName, string line)
{
    fstream myFile;
    myFile.open(fileName, ios::out | ios::app) ;

    if(myFile.is_open()) 
    {
        myFile << line << endl;
        myFile.close();
    }
}

vector<stBookshop> loadDataFromFile(string fileName)
{
    vector<stBookshop> vBook;
    fstream myFile;
    myFile.open(fileName, ios::in);

    if(myFile.is_open())
    {
        string line = "";
        stBookshop shop;
        while(getline(myFile, line))
        {
            shop = convertLine2Record(line);
            vBook.push_back(shop);
        }
        myFile.close();
    }

    return vBook;
}


vector<stBookshop> saveDataInFile(string fileName, vector<stBookshop> vBook)
{
    fstream myFile;
    myFile.open(fileName, ios::out); // Write Only without Append


    if(myFile.is_open())
    {
        string line = ""; 
        for(stBookshop & c : vBook)
        {
            if(c.mark4delete == false)
            {
                line = convertRecord2Line(c);
                myFile << line << endl;
            }
        }
        myFile.close(); 
    }

    return vBook;
}