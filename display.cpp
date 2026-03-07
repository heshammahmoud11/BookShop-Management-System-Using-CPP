#include"bookshop.h"


void printBookCard(stBookshop shop)
{
    cout << "\n\t**The Book Data As Following**\n";
    cout << "Book ID : " << shop.bookId << endl;
    cout << "The Book Title: " << shop.title << endl;
    cout << "The Book Author: " << shop.author << endl;
    cout << "The book Genre: " << shop.genre << endl; 
    cout << "The Book Price: "<< shop.price << endl;
    cout << "The Stock of Book: " << shop.stock << endl;
}

void print_1_BookData(stBookshop shop)
{
    cout << " | " << setw(15) << left << shop.bookId;
    cout << " | " << setw(25) << left << shop.title;
    cout << " | " << setw(20) << left << shop.author;
    cout << " | " << setw(20) << left << shop.genre;
    cout << " | " << setw(15) << left << shop.price;
    cout << " | " << setw(15) << left << shop.stock;
}



void showAllBooksScreen()
{
    system("clear");
    vector<stBookshop> vBook = loadDataFromFile(bookFile);

    cout << "\n\t\t\t\t Book's List [ " << vBook.size() << " ] Book(s)\n";
    cout << "\n--------------------------------------------------------------------"; 
    cout << "----------------------------------------------------------------\n";

    cout << " | " << left << setw(15) << "The Book Id";
    cout << " | " << left << setw(25) << "The Book Title";
    cout << " | " << left << setw(20) << "The Book Author"; 
    cout << " | " << left << setw(20) << "The Book Genre";
    cout << " | " << left << setw(15) << "The Book Price";
    cout << " | " << left << setw(15) << "The Book Stock";

    cout << "\n--------------------------------------------------------------------"; 
    cout << "----------------------------------------------------------------\n";
    if(vBook.size() == 0)
    {  
        cout <<"\nThere are No Books in This File\n";
      
    }else
    {
        for(stBookshop & c : vBook)
        {
            print_1_BookData(c);
            cout << endl;
        }
    }
    cout << "\n----------------------------------------------------------------"; 
    cout << "----------------------------------------------------------------\n";

    
}