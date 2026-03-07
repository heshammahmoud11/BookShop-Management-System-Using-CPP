#include "bookshop.h"


short getBookQuantity4Sale()
{
    cout << "Enter Number of The Copies: ";
    short num; 
    cin >> num; 
    return num; 
}

string getTime()
{
    time_t timeNow = time(0);
    tm * gmtm = gmtime(&timeNow);

    char buffer[50];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", gmtm);

    return string(buffer);
}

string getDate()
{
    time_t timeNow = time(0);
    tm * gmtm = gmtime(&timeNow);

    char buffer[50];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", gmtm);

    return string(buffer);
}

void printSaleReceipt(short numCopy, stBookshop shop, short stockAfter)
{
    cout << "\n============================================\n";
    cout << "\tBOOKSHOP MANAGEMENT SYSTEM\n";
    cout << "\t\tSALE RECEIPT\n";
    cout << "============================================\n";
    cout << "Date : " << getDate() << endl;
    cout << "Time: " << getTime() << endl;
    cout << "---------------------------------------------\n"; 
    cout << "Book ID: " << shop.bookId << endl; 
    cout << "Title : " << shop.title << endl;
    cout << "Author: " << shop.author << endl;
    cout << "---------------------------------------------\n";
    cout << "Price/Copy: " << shop.price << endl;
    cout << "Quantity: " << numCopy << endl;
    cout << "---------------------------------------------\n";
    cout << "Total Price: " << shop.price * numCopy << endl;
    cout << "---------------------------------------------\n";
    cout << "Stock Before: " << shop.stock << endl;
    cout << "Stock After : " << stockAfter << endl;
    cout << "============================================\n";
    cout << "\t Thank You for Your Purches!\n"; 
    cout << "============================================\n";

}

void saleBook(short copyNum, string bookId, vector<stBookshop> &vBook)
{
    stBookshop shop;
    short stockAFter = 0;
    char ans  = 'n'; 

    if(!findBookByID(bookId, vBook, shop))
    {
        cout << "Book Not Found!\n";
        return;
    }
    printBookCard(shop);
    if(copyNum <= shop.stock)
    {
        cout << "\nDo you Want to Confirm this transaction? [Y/N] : "; 
        cin >> ans;
        if(tolower(ans) == 'y')
        {
            for(auto & c : vBook)
            {
                if(c.bookId == bookId)
                {
                    stockAFter = c.stock - copyNum;
                    c.stock = stockAFter; 
                    break;
                }
            }
            saveDataInFile(bookFile, vBook);
            cout << "\n The Process Complete Successfully\n";
            printSaleReceipt(copyNum, shop, stockAFter);
        }

    }
    else
    {
        cout << "Sorry, Out of stock! Available: " << shop.stock << "\n";
        return;
    }
}

void restockBook(short bookNum, string bookId, vector<stBookshop> &vBook)
{
    stBookshop shop;
    char ans = 'n'; 
    short temp;
    
    if(!findBookByID(bookId, vBook, shop))
    {
        cout << "This Book ID [ "<< bookId << " ] NOt Found!\n"; 
        return ;
    }
    printBookCard(shop);
    cout << "\nDo you Want to Restock This Book? [Y/N]: ";
    cin >> ans;
    if(tolower(ans) == 'y')
    {
        for(stBookshop & c : vBook)
        {
            c.stock += bookNum;
            temp = c.stock;
            break;
        }
        saveDataInFile(bookFile, vBook) ;
        cout << "\nBook Restock Successfully!\n";
        cout << "\nYour Available Amount is [ "<< temp << " ] Book(s)\n"; 
    }

}

void showSellBookScreen() 
{
    system("clear");
    cout << "----------------------------------------\n";
    cout << "\t\t Sell Book Screen\n"; 
    cout << "----------------------------------------\n";

    string bookId = readBookId(); 
    short bookquantity =getBookQuantity4Sale(); 
    vector<stBookshop> vBook = loadDataFromFile(bookFile);
   // stBookshop shop;

    saleBook(bookquantity, bookId, vBook);

}

void showRestockBookScreen()
{
    system("clear");
    cout << "-----------------------------------------\n";
    cout << "\t\t Restock Book Screen\n"; 
    cout << "-----------------------------------------\n";

    string bookId = readBookId();
    short usrNumber = getBookQuantity4Sale();
    vector<stBookshop> vBook = loadDataFromFile(bookFile);

    restockBook(usrNumber, bookId, vBook);

}


void print_1_bookStock(stBookshop shop)
{
    cout << " | " << left << setw(10) << shop.bookId;
    cout << " | " << left << setw(30) << shop.title;
    cout << " | " << left << setw(15) << shop.stock;
}

void showBooksScreen()
{
    system("clear"); 

    vector<stBookshop> vBook = loadDataFromFile(bookFile);

    cout << "\n=============================================================\n";
    cout << "\tNumber of Books in Stocks [ " << vBook.size() << " ] Book(s)\n";
    cout << "=============================================================\n";
    cout << " | " << left << setw(10) << "Book ID";
    cout << " | " << left << setw(30) << "Book Title";
    cout << " | " << left << setw(15) << "Book Stock";
    cout << "=============================================================\n";

    if(vBook.size() == 0)
    {
        cout << "\nSorry! There are No Books in Stock\n";
    }else
    {
        for(stBookshop & c : vBook)
        {
            print_1_bookStock(c);
            cout << endl;
        }
    }
    cout << "\n=============================================================\n";
}

void goBack2TransactionMenu()
{
    cout << "\nPress any key to go back to Transaction Menu....";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    showTransactionMenu();
}

short transactionMenuOptions()
{
    cout << "Coose what you want to do from [1 : 4]: ";
    short num;
    cin >> num;
    return num;
}

void excuteTransactionMenu(enTransactionOptions option)
{
    switch(option)
    {
        case enTransactionOptions::eSellBook : 
        {
            showSellBookScreen();
            goBack2TransactionMenu();
            break;
        }
        case enTransactionOptions::eRestockBook : 
        {
            showRestockBookScreen();
            goBack2TransactionMenu();
            break;
        }
        case enTransactionOptions::eShowBookRestock :
        {
            showBooksScreen(); 
            goBack2TransactionMenu();
            break;
        }
        case enTransactionOptions::eBack2MainMenu :
        {
            goBack2MainMenu();
            break;
        }
    }
}

void showTransactionMenu()
{
    system("clear");
    cout << "============================================\n";
    cout << "\t Transaction Menu Screen\n"; 
    cout << "============================================\n";
    cout << "\t[1] Sell a Book\n"; 
    cout << "\t[2] Restock a Book\n"; 
    cout << "\t[3] Show Books Restock\n"; 
    cout << "\t[4] Back to Main Menu\n";
    cout << "============================================\n";
    excuteTransactionMenu(enTransactionOptions (transactionMenuOptions()));

}