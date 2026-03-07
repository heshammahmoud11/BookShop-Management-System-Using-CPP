#include "bookshop.h"

void showMainMenu();

int chooseMenuOption()
{
    int num;
    cout << "\nChoose what Do You Want to Do? [1-7]: ";
    cin >> num;
    return num;
}

void goBack2MainMenu()
{
    cout <<"\nPress Any key to go back to Main Menu....";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    showMainMenu();
}

void excuteShowMainMenu(enMainMenuOperations option)
{
    switch(option)
    {
        case enMainMenuOperations::eShowAllBooks :
        {
            showAllBooksScreen();
            goBack2MainMenu();
            break;
        }
        case enMainMenuOperations::eAddBook :
        {
            addAllBooks();
            goBack2MainMenu();
            break;
        }
        case enMainMenuOperations::eDeleteBook :
        {
            showDeleteBookScreen();
            goBack2MainMenu();
            break;
        }
        case enMainMenuOperations::eUpdateBook :
        {
            showUpdateBookScreen();
            goBack2MainMenu();
            break;
        }
        case enMainMenuOperations::eFindBook :
        {
             showFindBookScreen();
             goBack2MainMenu();
             break;
        }
        case enMainMenuOperations::eTransaction :
        {
            showTransactionMenu();
            //goBack2MainMenu();
            break;
        }
        case enMainMenuOperations::eExit : 
        {
            showExitScreen();
            break;
        }
        default : 
          cout << "\nPlease Enter available number from [1 : 7]\n";
            
    }
}

 
void showMainMenu()
{
    system("clear");
    cout << "============================================\n";
    cout << "\t BOOKSHOP MANAGEMENT SYSTEM\n";
    cout << "============================================\n";
    cout << "\t[1] Show All Books\n";
    cout << "\t[2] Add New Book\n";
    cout << "\t[3] Delete Book\n";
    cout << "\t[4] Update Book\n";
    cout << "\t[5] Find Book\n";
    cout << "\t[6] Transactions\n";
    cout << "\t[7] Exit\n";
    cout << "============================================\n";
    excuteShowMainMenu((enMainMenuOperations)chooseMenuOption());
}




int main()
{
    showMainMenu();
     return 0;

}