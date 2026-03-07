#include "bookshop.h"

vector<string> splitString(string str, string delim)
{
    vector<string> vString;
    string word = "";

    short pos = 0;

    while((pos = str.find(delim)) != string::npos)
    {
        word = str.substr(0, pos);
        if(word != "")
        {
            vString.push_back(word);
        }
        str.erase(0, pos + delim.length());
    }

    if(str != "")
        vString.push_back(str);

    return vString;
}

string convertRecord2Line(stBookshop bookshop, string delim)
{
    string word = "";

    word += bookshop.bookId + delim;
    word += bookshop.title + delim;
    word += bookshop.author + delim;
    word += bookshop.genre + delim;
    word += to_string(bookshop.price )+ delim;
    word += to_string(bookshop.stock) ; 

    return word;
}

stBookshop convertLine2Record(string str, string delim)
{
    stBookshop shop;

    vector<string> vString = splitString(str, delim);

    shop.bookId = vString[0];
    shop.title = vString[1];
    shop.author = vString[2];
    shop.genre = vString[3];
    shop.price = stod(vString[4]);
    shop.stock = stoi(vString[5]);

    return shop;
}



stBookshop readBookData()
{
    stBookshop shop;

    cout << "Enter the Book Data to Add\n";
    cout << "Enter The Book ID: ";
    getline(cin >> ws, shop.bookId);

    while (checkExistByBookID(shop.bookId, bookFile))
    {
        cout << "\nThis Book is Already Exist, Enter anothe Book: ";
        getline(cin, shop.bookId);
    }

    cout <<"Enter The Book Title: ";
    getline(cin, shop.title);
    cout << "Enter The Book Author: ";
    getline(cin, shop.author);
    cout << "Enter The Book Genre: ";
    getline(cin, shop.genre);
    cout << "Enter The Book Price: ";
    cin >> shop.price;
    cout << "Enter Stock Quantity to Add: ";
    cin >> shop.stock; 

    return shop;
    
}

void add_1_bookInFile()
{
    stBookshop shop = readBookData();
    string line = convertRecord2Line(shop);
    saveLine_N_File(bookFile, line);
}

void addAllBooks()
{
    char ans = 'n';
    do
    {
        system("clear");
        cout << "\n===========================================\n";
        cout << "\t\tAdd New Book Screen\n";
        cout << "\n===========================================\n";

        add_1_bookInFile();

        cout << "\nBook's Data Addedd Successfully. Do You Want to Add New One? [Y/N]: ";
        cin >> ans;
    } while (tolower(ans) == 'y');
    
}

string readBookId()
{
    string str;
    cout << "Enter the Book ID: ";
   // getline(cin, str);
    cin >> str;
    return str;
}


bool findBookByID(string bookId, vector<stBookshop> vBook, stBookshop & shop)
{

    for(stBookshop & c : vBook)
    {
        if(c.bookId == bookId)
        {
            shop = c;
            return true;
        }
    }

    return false;
}

bool markBook4Delete(string bookId, vector<stBookshop> & vBook)
{
    for(stBookshop & c : vBook)
    {
        if(c.bookId == bookId)
        {
            c.mark4delete = true;
            return true;
        }
    }
    return false;
}

void deleteBookFromFile(string bookId, vector<stBookshop> &vBook )
{
    stBookshop shop; 
    char ans = 'n';

    if(findBookByID(bookId, vBook, shop))
    {
        printBookCard(shop); 
        cout << "\nDo You Want to Delete This Book?[Y/N]: ";
        cin >> ans;
        if(tolower(ans) == 'y')
        {
            markBook4Delete(bookId, vBook);
            // Save Other books that not marked !
            saveDataInFile(bookFile, vBook);
            // Refresh New Books in File
            vBook = loadDataFromFile(bookFile);
            cout <<"\nThe Book Deleted Successfully\n";
        }
    }
   // else
    // {
    //     cout << "This Book ID [ " << bookId << " ] Not Found!\n";
    // }

}

stBookshop readBookData4Update(string bookId)
{
    stBookshop shop;

    shop.bookId = bookId ;

    cout << "\n##Enter Book Data to Update##\n";
    cout << "Enter The Book Title: ";
    getline(cin >> ws, shop.title);
    cout << "Enter The Book Author: ";
    getline(cin, shop.author);
    cout << "Enter The Book Genre: ";
    getline(cin , shop.genre);
    cout << "Enter The Book Price: ";
    cin >> shop.price;
    cout << "Enter The Book Stock: ";
    cin >>  shop.stock ;

    return shop;
}

void updateBookDataById(string bookId, vector<stBookshop> & vBook)
{
    stBookshop shop; 
    char ans = 'n';

    if(findBookByID(bookId, vBook, shop))
    {
        printBookCard(shop);
        cout << "\nDo You Want to Update This Book? [Y/N]: ";
        cin >> ans;
        if(tolower(ans) == 'y')
        {
            for(stBookshop & c : vBook)
            {
                if(c.bookId == bookId)
                {
                    c = readBookData4Update(bookId);
                    break; 
                }
            }
            saveDataInFile(bookFile, vBook);

            cout << "\nThe Book Data Saved Successfully\n"; 

        }
     }else
    {
        cout << "this Book Id [ " << bookId << " ] is Not Found!\n";
    }
}

void showDeleteBookScreen()
{
    system("clear");
    cout << "-------------------------------------------\n";
    cout << "\t\tDelete Book Screen\n"; 
    cout << "-------------------------------------------\n";

    string bookId = readBookId();
    vector<stBookshop> vBook = loadDataFromFile(bookFile);

    deleteBookFromFile(bookId, vBook); 

}

void showUpdateBookScreen()
{
    system("clear");
    cout << "-------------------------------------------\n";
    cout << "\t\t Update Book Screen\n"; 
    cout << "-------------------------------------------\n";

    string bookId = readBookId();
    vector<stBookshop> vBook = loadDataFromFile(bookFile);

    updateBookDataById(bookId, vBook);

}

void showFindBookScreen()
{
    system("clear");
    cout << "-------------------------------------------\n";
    cout << "\t\tFind Book Screen\n"; 
    cout << "-------------------------------------------\n";

    string bookId = readBookId();
    vector<stBookshop> vBook = loadDataFromFile(bookFile);
    stBookshop shop;

        if(findBookByID(bookId, vBook, shop))
            printBookCard(shop);
        else
            cout << "This Book Id [ " << bookId << " ] is Not Found\n"; 
        
 
}

void showExitScreen()
{
    system("clear");
    cout << "-------------------------------------------\n";
    cout << "\t\t Program Ends :-) \n"; 
    cout << "-------------------------------------------\n";

}