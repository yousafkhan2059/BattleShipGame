#include<iostream>
#include<windows.h>
#include<string>
#include<cstdlib>
#include<ctime>
#include<fstream>
using namespace std;

//globalvariable
int shipColor=12;
char player1Board[10][10];
char player2Board[10][10];
char player1AttackBoard[10][10];
char player2AttackBoard[10][10];
int player1Score=0;
int player2Score=0;
// arr ship
string shipNames[5]={"Aircraft Carrier", "Battleship", "Destroyer", "Submarine", "Patrol Boat"};
int shipSizes[5]={5, 4, 3, 3, 2};
//data ship
int player1ShipRows[5],player1ShipCols[5],player1ShipHits[5];
bool player1ShipVertical[5];
int player2ShipRows[5],player2ShipCols[5],player2ShipHits[5];
bool player2ShipVertical[5];


//clrg
void clearScreen()
{
    system("cls");
}
//colour
void setColor(int textColor,int bgColor)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bgColor * 16 + textColor);
}
//ship color choose
void chooseShipColor()
{
int colorChoice;
    while(true)
    {
clearScreen();
setColor(11,0);
cout<<"\n========================================================\n";
cout<<"          CHOOSE YOUR SHIP COLOR\n"<<endl;
cout<<"========================================================\n";
setColor(7,0);
setColor(12,0);
cout<<"1. ";
setColor(7,0);
cout<<"Red\n";
setColor(9,0);
cout<<"2. ";
setColor(7,0);
cout<<"Blue\n";        
setColor(10,0);
cout<<"3. ";
setColor(7,0);
cout<<"Green\n";
setColor(14,0);
cout<<"4. ";
setColor(7,0);
cout<<"Yellow\n";        
setColor(11,0);
cout<<"\n========================================================\n";
setColor(7,0);
cout<<"Enter your choice (1-4): ";
cin>>colorChoice;
        switch(colorChoice)
        {
            case 1:
           shipColor=12;
            return;


            case 2:
              shipColor=9;  
              return;
            case 3:
             shipColor=10; 
              return;
            case 4:
             shipColor=14;
             return;
            default:

                setColor(12,0);
                cout<<"\nInvalid Choice Try again.\n";
                setColor(7,0);
                system("pause");
        }
    }
}
//board initialize
void initializeBoard(char board[10][10])
{
    for(int i=0;i<10;i++)
        for(int j=0;j<10;j++)
            board[i][j]='~';
}

//initialize ship data
void initializeShipData(int shipRows[],int shipCols[],int shipHits[], bool shipVertical[])
{
    for(int i=0;i<5;i++)
    {
        shipRows[i]=-1;
        shipCols[i]=-1;
        shipHits[i]=0;
        shipVertical[i]=false;
    }
}

//print small board
void printSmallBoard(char board[10][10],bool hideShips,string title="ENEMY")
{
    setColor(12,0);
    cout<<"    "<<title<<endl;
    setColor(8,0);
    cout<<"  0 1 2 3 4 5 6 7 8 9\n";
    for (int r=0;r<10;r++)
    {
        cout<<r<<" ";
        for(int c=0;c<10;c++)
        {
            char cell=board[r][c];
            if(cell=='S' && hideShips)
            {
                cout<<"~ ";
            }
            else if(cell=='S')
            {
                cout<<"S ";
            }
            else if(cell=='X')
            {
                setColor(12,0);
                cout<<"X ";
                setColor(7,0);
            }
            else if(cell=='O')
            {
                setColor(9,0);
                cout<<"O ";
                setColor(7,0);
            }
            else if(cell=='D')
            {
                setColor(13,0);
                cout<<"D ";
                setColor(7,0);
            }
            else
            {
                cout<<"~ ";
            }
        }
        cout<<endl;
    }
    setColor(7,0);
}
//print large board
void printLargeBoard(char board[10][10],bool hideShips,string title="YOUR BOARD")
{
    setColor(14,0);
    cout<<"                 " <<title<<endl;
    setColor(7,0);
    cout<<"       0     1     2     3     4     5     6     7     8     9" << endl;
    cout<< "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;

    for (int r=0;r<10;r++)
    {
        cout<<"  "<<r<<" |";
        for(int c=0;c<10;c++) {
            char cell=board[r][c];

            if(cell=='S' && hideShips)
            {
                setColor(9, 1);
                cout<<"  ~  ";
            }
            else if (cell == 'S')
            {
                setColor(15, shipColor);
                cout << "  S  ";
            }
            else if (cell == 'X') {
                setColor(15, 4);
                cout << "  X  ";
            }
            else if (cell == 'O') {
                setColor(8, 0);
                cout << "  O  ";
            }
            else if (cell == 'D') {
                setColor(13, 5);
                cout << "  D  ";
            }
            else {
                setColor(9, 1);
                cout << "  ~  ";
            }
            setColor(7,0);
            cout << "|";
        }
        cout << endl;
        cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    }
}

//3 boards 
void printThreeBoards(char enemyBoard[10][10],char opponentBoard[10][10],char playerBoard[10][10], 
                     string playerName,bool isPlayer1Turn=true)
                     {
    clearScreen();
    setColor(11,0);
    cout<<"\n================================ "<<playerName<<" Turn ===============================================================================================================================\n";
    setColor(7,0);
    
    //space 3 boards
    const int LEFT_WIDTH=25;//left width
    const int MIDDLE_WIDTH = 55;//middle

    //header 3 board
    setColor(12,0);
    cout<<" Player Board";
    cout<<string(LEFT_WIDTH - 12, ' ');
    setColor(14,0);
    cout<<"                   Opponent Board";
    cout<<string(MIDDLE_WIDTH - 45, ' ');
    setColor(10,0);
    cout<<"                                Enemy Board\n";
    setColor(7,0);
    
    //columns
    setColor(8,0);
    cout<<"  0 1 2 3 4 5 6 7 8 9";
    cout<<string(LEFT_WIDTH - 21, ' ');
    cout<<"       0     1     2     3     4     5     6     7     8     9";
    cout<<string(MIDDLE_WIDTH - 55, ' ');
    cout<<"        0 1 2 3 4 5 6 7 8 9\n";
    setColor(7,0);
    //Horizontal
    cout<<"  ";
    for(int i=0;i<21;i++) 
    cout<<"-";
    cout<<string(LEFT_WIDTH - 21, ' ');
    cout<<"  +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+";
    cout<<string(MIDDLE_WIDTH - 55, ' ');
    cout<<"    ";
    for(int i=0;i<21;i++) 
    cout<<"-";
    cout<<endl;
    
    //row by row boards print
    for (int r=0;r<10;r++)
    {
        //left board
        setColor(8,0);
        cout<<r<<" ";
        setColor(7,0);
        for(int c=0;c<10;c++)
        {
            char cell=enemyBoard[r][c];
            if(cell=='S')
            {
                //hide enemy ships
                cout<<". ";
            }
            else if(cell=='X')
            {
                setColor(12,0);
                cout<<"X ";
                setColor(7,0);
            }
            else if(cell=='O')
            {
                setColor(9,0);
                cout<<"O ";
                setColor(7,0);
            }
            else if(cell=='D')
            {
                setColor(13,0);
                cout<<"D ";
                setColor(7,0);
            }
            else
            {
                cout<<". ";
            }
        }
        
        // spacing left and middle board
        cout<<string(LEFT_WIDTH - 21,' ');
        //middle boards current
        setColor(8,0);
        cout<<"  "<<r<<" |";
        setColor(7,0);
        for(int c=0; c<10;c++)
        {
            char cell=opponentBoard[r][c];
            if(cell=='S')
            {
                setColor(9,1);
                cout<<"  ~  ";
            }
            else if(cell=='X') {
                setColor(15,4);
                cout<<"  X  ";
            }
            else if(cell=='O')
            {
                setColor(8,0);
                cout<<"  O  ";
            }
            else if(cell=='D')
            {
                setColor(13,5);
                cout<<"  D  ";
            }
            else{
                setColor(9,1);
                cout<<"  ~  ";
            }
            setColor(7,0);
            cout<<"|";
        }
        
        //spacing between middle and right board
        cout<<string(MIDDLE_WIDTH - 55, ' ');
        
        //right player own board
        setColor(8,0);
        cout<<"   "<<r<<" ";
        setColor(7,0);
        for(int c=0;c<10;c++)
        {
            char cell=playerBoard[r][c];
            if (cell=='S')
            {
                //setColor(9,);
                cout<<". ";
                setColor(7,0);
            }
            else if(cell=='X')
            {
                setColor(12,0);
                cout<<"X ";
                setColor(7,0);
            }
            else if(cell=='O')
            {
                setColor(9,0);
                cout<<"O ";
                setColor(7,0);
            }
            else if(cell=='D')
            {
                setColor(13,0);
                cout<<"D ";
                setColor(7,0);
            }
            else{
                cout<<". ";
            }
        }
        cout<<endl;
        
        //middle board separate lines
        if(r<9)
        {
            cout<<string(LEFT_WIDTH, ' ');
            cout<<"    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+";
            cout<<string(MIDDLE_WIDTH - 55, ' ');
            cout<<endl;
        }
    }
    
    //print bottom line
    cout<<string(LEFT_WIDTH, ' ');
    cout<<"    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+";
    cout<<string(MIDDLE_WIDTH - 55, ' ');
    cout<<endl;
    setColor(11,0);
    cout<<"\n===============================================================================================================================================================================================\n";
    setColor(7,0);
}
//select ships
void selectShipsWithCustomOrder(int shipIndices[],string playerName)
{
    clearScreen();
    setColor(11,0);
    cout<<"\n========== " << playerName << " - SELECT YOUR SHIPS ==========\n";
    setColor(7,0);
    bool usedShips[]={false, false, false, false, false};
    for(int i=0; i<5;i++)
    {
        int shipChoice;
        while(true)
        {
            clearScreen();
            setColor(14,0);
            cout<<"\n===== Select Ships "<<(i+1)<<" OF 5 =====\n";
            setColor(7,0);
            cout<<"\nAvailable Ships:\n";
            for(int j=0; j<5;j++)
            {
                if(!usedShips[j])
                {
                    cout<<(j+1)<<". "<<shipNames[j]<<" (Size: "<<shipSizes[j] << ")"<<endl;
                }
            }
            cout<<"\nEnter Ship Choice (1-5): ";
            cin>>shipChoice;
            if(shipChoice<1 || shipChoice>5 || usedShips[shipChoice-1])
            {
                setColor(12,0);
                cout << "Invalid Choice or Ship Already Selected! Try Again.\n";
                setColor(7,0);
                system("pause");
                continue;
            }
            shipIndices[i]=shipChoice-1;
            usedShips[shipChoice-1]=true;
            setColor(10,0);
            cout<<endl<< shipNames[shipChoice-1]<<" (Size: " <<shipSizes[shipChoice-1]<< ") selected!" << "\n";
            setColor(7,0);
            system("pause");
            break;
        }
    }
}

//preview board
void printSingleBoard(char board[10][10],string title="Player Board",
                      int previewRow=-1, int previewCol=-1, int previewSize=0, bool previewVertical=false,
                      bool showPreview=false,bool previewValid=true)
                      {
    setColor(14,0);
    cout<<"                 " <<title<<endl;
    setColor(7,0);

    cout<<"       0     1     2     3     4     5     6     7     8     9\n";
    cout<<"    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";
    for (int r=0;r<10;r++)
    {
        cout<<"  "<<r<<" |";
        for(int c=0; c<10;c++)
        {
            bool printedPreview=false;
            if(showPreview && previewRow >=0)
            {
                if(previewVertical)
                {
                    if(c==previewCol && r>=previewRow && r<previewRow + previewSize)
                    {
                        if (previewValid) 
                        setColor(10,0);
                        else 
                        setColor(12,0);
                        cout<<"  P  ";
                        setColor(7,0);
                        cout<<"|";
                        printedPreview=true;
                    }
                } else
                {
                    if(r==previewRow && c>=previewCol && c<previewCol + previewSize)
                    {
                        if(previewValid) 
                        setColor(10,0);
                        else 
                        setColor(12,0);
                        cout<<"  P  ";
                        setColor(7,0);
                        cout<<"|";
                        printedPreview=true;
                    }
                }
            }

            if(printedPreview) 
            continue;

            char cell=board[r][c];
            if(cell=='S') 
            {
                setColor(15,shipColor);
                cout<<"  S  ";
            }
            else if(cell=='X')
            {
                setColor(15,4);
                cout<<"  X  ";
            }
            else if (cell=='O')
            {
                setColor(8,0);
                cout<<"  O  ";
            }
            else if (cell=='D')
            {
                setColor(13,5);
                cout<<"  D  ";
            }
            else 
            {
                setColor(9,1);
                cout<<"  ~  ";
            }
            setColor(7,0);
            cout<<"|";
        }
        cout<<endl;
        cout<<"    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";
    }
}

//check ship place
bool canPlaceShip(char board[10][10],int row, int col,int size,bool isVertical)
{
    if(isVertical)
    {
        if(row+size>10) 
        return false;
        for(int i=0; i<size;i++)
        {
            if(board[row+i][col] != '~') 
            return false;
        }
    } else
    {
        if(col+size>10) 
        return false;
        for (int i=0; i<size;i++){
            if (board[row][col+i] != '~') 
            return false;
        }
    }
    return true;
}

//ship place
void placeShip(char board[10][10],int row, int col, int size, bool isVertical)
{
    if(isVertical)
    {
        for(int i=0; i<size;i++)
        {
            board[row + i][col]='S';
        }
    } else
    {
        for(int i=0;i<size;i++)
        {
            board[row][col+i]='S';
        }
    }
}

//player place shipment
void setPlayerShips(char board[10][10], int shipRows[], int shipCols[], int shipHits[], bool shipVertical[], string playerName)
{
    int shipIndices[5];
    //ship order
    selectShipsWithCustomOrder(shipIndices,playerName);
    for (int i=0;i<5;i++)
    {
        int shipIndex=shipIndices[i];
        while (true)
        {
            clearScreen();
            setColor(11,0);
            cout<<"\n========== "<<playerName<<" - Place  Your Ships =========="<<endl;
            setColor(7,0);
            setColor(14,0);
            cout<<"Ship: "<<shipNames[shipIndex]<<" (Size: "<<shipSizes[shipIndex]<<")"<<endl;
            cout<<"Ships remaining: "<<(5-i)<<endl;
            setColor(7,0);
            printSingleBoard(board, playerName + "'s BOARD");
            int choice;
            cout<<"\n1. Manual Placement\n";
            cout<<"2. Random Placement\n";
            cout<<"Enter choice: ";
            cin>>choice;
            int row,col;
            bool isVertical=false;

            if (choice==1)
            {
                cout<<"Enter Row (0-9): ";
                cin>>row;
                cout<<"Enter Column (0-9): ";
                cin>>col;
                char orientation;
                cout<<"Orientation (H for Horizontal, V for Vertical): ";
                cin>>orientation;
                isVertical=(orientation=='V' || orientation=='v');
                bool validPreview=canPlaceShip(board, row, col, shipSizes[shipIndex], isVertical);
                clearScreen();
                setColor(11,0);
                cout<<"\nPreview For " << shipNames[shipIndex]<<" (Size: "<<shipSizes[shipIndex] << ")\n";
                setColor(7,0);
                printSingleBoard(board, playerName + "'s Board (Preview)", row, col, shipSizes[shipIndex], isVertical, true, validPreview);
                if(!validPreview)
                {
                    setColor(12,0);
                    cout<<"\nInvalid Placement (Out of Bounds or Overlaps). Press Any Key to Re-enter."<<endl;
                    setColor(7,0);
                    system("pause");
                    continue;
                }
                char confirm;
                cout<<"\nPlace Ship Here? (Y/N) or (y/n):";
                cin>>confirm;
                if (confirm =='Y' || confirm =='y') {
                    placeShip(board, row, col, shipSizes[shipIndex], isVertical);
                    shipRows[shipIndex]=row;
                    shipCols[shipIndex]=col;
                    shipVertical[shipIndex] =isVertical;
                    shipHits[shipIndex]=0;
                    break;
                } else 
                {
                    continue;
                }

            } else if(choice==2)
            {
                int r2;
                int c2;
                bool v2;
                do {
                    r2=rand()%10;
                    c2=rand()%10;
                    v2=rand()%2;
                } while (!canPlaceShip(board,r2,c2,shipSizes[shipIndex],v2));
                placeShip(board,r2,c2,shipSizes[shipIndex],v2);
                shipRows[shipIndex]=r2;
                shipCols[shipIndex]=c2;
                shipVertical[shipIndex]=v2;
                shipHits[shipIndex]=0;
                setColor(10,0);
                cout<<"\nShip Placed Randomly!\n";
                setColor(7,0);
                system("pause");
                break;
            } else 
            {
                setColor(12,0);
                cout << "Invalid Choice!\n";
                setColor(7,0);
                system("pause");
            }
        }
    }
    clearScreen();
    setColor(10,0);
    cout<<playerName<<" - All Ships Placed!\n";
    setColor(7,0);
    printSingleBoard(board,playerName + " Board");
    system("pause");
}

//random ship placement
void setRandomShips(char board[10][10],int shipRows[],int shipCols[],int shipHits[],bool shipVertical[])
{
    for (int i=0; i<5;i++)
    {
        int row;
        int col;
        bool isVertical;
        do {
            row=rand()%10;
            col=rand()%10;
            isVertical=rand()%2;
        } while(!canPlaceShip(board, row, col, shipSizes[i], isVertical));
        placeShip(board,row,col,shipSizes[i],isVertical);
        shipRows[i]=row;
        shipCols[i]=col;
        shipVertical[i]=isVertical;
        shipHits[i]=0;
    }
}

//ship destroyed check
void checkShipDestroyed(char board[10][10],int shipRows[],int shipCols[],int shipHits[],bool shipVertical[])
{
    for (int i=0; i<5;i++)
    {
        if (shipHits[i]==shipSizes[i])
        {
            int row=shipRows[i];
            int col=shipCols[i];

            if (shipVertical[i])
            {
                for (int j=0; j<shipSizes[i];j++)
                {
                    board[row+j][col]='D';
                }
            } else
            {
                for (int j=0; j<shipSizes[i];j++)
                {
                    board[row][col+j]='D';
                }
            }
        }
    }
}

//player attack
int playerAttack(char opponentBoard[10][10],char attackBoard[10][10],char playerBoard[10][10], 
                int &score, int opponentShipRows[], int opponentShipCols[], int opponentShipHits[], bool opponentShipVertical[], 
                string attackerName, int numShots, bool isPlayer1)
                {
    int successfulShots=0;
    for(int shot=0;shot<numShots;shot++)
    {
        int row;
       int col;
        setColor(11,0);
        cout<<"\n=== "<<attackerName<<" Turn To Attack (Shot "<<(shot + 1)<<"/"<<numShots<<") ==="<<endl;
        setColor(7,0);
        cout<<"Enter attack row (0-9): ";
        cin>>row;
        cout<<"Enter attack column (0-9): ";
        cin>>col;
        if (row<0 || row>=10 || col<0 || col>=10)
        {
            setColor(12,0);
            cout<<"Invalid Coordinates!\n";
            setColor(7,0);
            shot--;
            continue;
        }

        if(attackBoard[row][col]=='X' || attackBoard[row][col]=='O' || attackBoard[row][col]=='D')
        {
            setColor(12,0);
            cout<<"You Already Attacked This Cell\n";
            setColor(7,0);
            shot--;
            continue;
        }


        if (opponentBoard[row][col]=='S' || opponentBoard[row][col]=='X')
        {
            attackBoard[row][col]='X';
            opponentBoard[row][col]='X';
            score+=10;
            successfulShots++;
            for (int i=0;i< 5;i++)
            {
                if (opponentShipVertical[i])
                {
                    if (col==opponentShipCols[i] && row>=opponentShipRows[i] && row<opponentShipRows[i]+shipSizes[i])
                    {
                        opponentShipHits[i]++;
                        if (opponentShipHits[i]==shipSizes[i])
                        {
                            setColor(13,5);
                            cout<<"\n*** " << shipNames[i] << " Destroyed ***\n" ;
                            setColor(7,0);
                            checkShipDestroyed(opponentBoard, opponentShipRows, opponentShipCols, opponentShipHits, opponentShipVertical);
                            checkShipDestroyed(attackBoard, opponentShipRows, opponentShipCols, opponentShipHits, opponentShipVertical);
                        } else
                        {
                            setColor(12,0);
                            cout<<"\n*** HIT! ***\n";
                            setColor(7,0);
                        }
                        break;
                    }
                } else
                {
                    if (row==opponentShipRows[i] && col>=opponentShipCols[i] && col<opponentShipCols[i] + shipSizes[i])
                    {
                        opponentShipHits[i]++;
                        if(opponentShipHits[i]==shipSizes[i])
                        {
                            setColor(13,5);
                            cout<<"\n*** "<<shipNames[i]<<" Destroyed ***\n";
                            setColor(7,0);
                            checkShipDestroyed(opponentBoard,opponentShipRows,opponentShipCols,opponentShipHits,opponentShipVertical);
                            checkShipDestroyed(attackBoard, opponentShipRows, opponentShipCols, opponentShipHits,opponentShipVertical);
                        } else
                        {
                            setColor(12,0);
                            cout<<"\n*** HIT! ***\n";
                            setColor(7,0);
                        }
                        break;
                    }
                }
            }
        } 
        else
        {
            attackBoard[row][col]='O';
            opponentBoard[row][col]='O';
            score -=1;
            setColor(8,0);
            cout<<"\n*** MISS! ***\n";
            setColor(7,0);
        }
        system("pause");
        if(shot<numShots - 1)
        {
            //update 3 boards
            if(isPlayer1)
            {
                printThreeBoards(player1AttackBoard,player2Board,player1Board,attackerName,true);
            } 
            else
            {
                printThreeBoards(player2AttackBoard,player1Board,player2Board,attackerName,false);
            }
        }
    }
    
return successfulShots;
}

//computer attack
void computerAttack(char playerBoard[10][10],char attackBoard[10][10],int &score, 
                   int playerShipRows[],int playerShipCols[],int playerShipHits[],bool playerShipVertical[],int numShots)
                   {
    setColor(11,0);
    cout<<"\n===Compter Turn ===\n";
    setColor(7,0);
    for(int shot=0;shot<numShots;shot++)
    {
        int row;
         int col;
        do 
        {
            row=rand()%10;
            col=rand()%10;
        } while (attackBoard[row][col]=='X' || attackBoard[row][col]=='O' || attackBoard[row][col]=='D');
        cout<<"\nComputer Attacks: Row "<<row<<", Column "<<col<<endl;
        if (playerBoard[row][col]=='S' || playerBoard[row][col]=='X')
        {
            attackBoard[row][col]='X';
            playerBoard[row][col]='X';
            score +=10;
            for(int i=0;i<5;i++)
            {
                if(playerShipVertical[i])
                {
                    if(col==playerShipCols[i] && row>=playerShipRows[i] && row<playerShipRows[i] + shipSizes[i])
                    {
                        playerShipHits[i]++;
                        if(playerShipHits[i]==shipSizes[i])
                        {
                            setColor(13,5);
                            cout<<"Computer Destroyed Your "<<shipNames[i]<<"!"<<endl;
                            setColor(7,0);
                            checkShipDestroyed(playerBoard,playerShipRows,playerShipCols,playerShipHits, playerShipVertical);
                            checkShipDestroyed(attackBoard,playerShipRows,playerShipCols,playerShipHits,playerShipVertical);
                        } else
                        {
                            setColor(12,0);
                            cout<<"Computer HIT Your Ship\n";
                            setColor(7,0);
                        }
                        break;
                    }
                } else
                {
                    if(row==playerShipRows[i] && col>=playerShipCols[i] && col<playerShipCols[i] + shipSizes[i])
                    {
                        playerShipHits[i]++;
                        if(playerShipHits[i]==shipSizes[i])
                        {
                            setColor(13,5);
                            cout<<"Computer Destroyed Your "<<shipNames[i]<<"!"<<endl;
                            setColor(7,0);
                            checkShipDestroyed(playerBoard,playerShipRows,playerShipCols, playerShipHits,playerShipVertical);
                            checkShipDestroyed(attackBoard,playerShipRows,playerShipCols, playerShipHits,playerShipVertical);
                        } else
                        {
                            setColor(12,0);
                            cout<<"Computer HIT Your Ship\n";
                            setColor(7,0);
                        }
                        break;
                    }
                }
            }
        } 
        else
        {
            attackBoard[row][col]='O';
            playerBoard[row][col]='O';
            score -=1;
            setColor(8,0);
            cout<<"Computer Missed\n";
            setColor(7,0);
        }
        Sleep(800);
    }
    system("pause");
}


//check ships destroyed
bool allShipsDestroyed(int shipHits[])
{
    for(int i=0;i<5;i++)
    {
        if(shipHits[i]<shipSizes[i])
        {
              return false;
        }
    }
return true;
}

//result
void displayResult(int player1Score,int player2Score,string player1Name,string player2Name)
{
    clearScreen();
    setColor(14,0);
    cout<<"\n========================================\n";
    cout<<"          GAME OVER!\n";
    cout<<"========================================\n";
    setColor(7,0);
    if (player1Score>player2Score)
    {
        setColor(10,0);
        cout<<"\n*** "<<player1Name<<" WINS! ***\n";
        setColor(7,0);
    } else if(player2Score > player1Score)
    {
        setColor(12,0);
        cout<<"\n*** "<<player2Name<<" WINS! ***\n";
        setColor(7,0);
    } else
    {
        setColor(14,0);
        cout<<"\n*** It is  DRAW ***\n";
        setColor(7,0);
    }
    cout<<"\nFinal Scores:\n";
    cout<<player1Name<<": "<<player1Score<<endl;
    cout<<player2Name<<": "<<player2Score<<endl;
    setColor(14,0);
    cout<<"========================================\n";
    setColor(7,0);
}

//save leaderboard
void saveToLeaderboard(string playerName,int score)
{
    ofstream file("highscores.txt",ios::app);
    if (file.is_open())
    {
        file<<playerName<<" " <<score<<endl;
        file.close();
    }
}

// Bubble sort for leaderboard entries
void bubbleSort(string entryNames[], int entryScores[],int n)
{
    for (int i=0; i<n-1;i++)
    {
        for (int j=0; j<n-i-1;j++)
        {
            if (entryScores[j] < entryScores[j+1])
            { 
                string temp1 = entryNames[j];
                int temp = entryScores[j];

                entryScores[j] = entryScores[j+1];
                entryNames[j] = entryNames[j+1];

                entryScores[j+1] = temp;
                entryNames[j+1] = temp1;
                
                
            }
        }
    }
}

//show leaderboard
void showLeaderboard()
{
    clearScreen();
    setColor(11,0);
    cout<<"\n========================================\n";
    cout<<"           LEADERBOARD\n";
    cout<<"========================================\n";
    setColor(7,0);
    
    ifstream file("highscores.txt");
    if (file.is_open())
    {
        const int MAX_ENTRIES=100; // Maximum entries to store
        string entryNames[MAX_ENTRIES];
        int entryScores[MAX_ENTRIES];
        int entryCount=0;
        string name;
        int score;
        
        // Read all entries
        while(file>>name>>score && entryCount<MAX_ENTRIES)
        {
            entryNames[entryCount] = name;
            entryScores[entryCount]=score;
            entryCount++;
        }
        file.close();
        
        // Sort entries by score in descending order using bubble sort
        bubbleSort(entryNames, entryScores, entryCount);
        
        // Display top 10 entries
        int rank = 1;
        for(int i=0; i<entryCount && i<10;i++)
        {
            if(rank==1)
            {
                setColor(14,0); // Gold for 1st
                cout<<rank<<". "<<entryNames[i]<<" - "<<entryScores[i]<<" Points (WINNER!)"<<endl;
            }
            else if(rank==2)
            {
                setColor(7,0); // Silver for 2nd
                cout << rank << ". " << entryNames[i] << " - " << entryScores[i] << " points" << endl;
            }
            else if(rank==3)
            {
                setColor(6,0); // Bronze for 3rd
                cout<<rank<<". "<<entryNames[i]<<" - "<<entryScores[i]<<" points"<< endl;
            }
            else
            {
                setColor(7,0); // Normal for others
                cout<<rank<<". "<<entryNames[i]<<" - "<<entryScores[i]<<" points"<<"\n";
            }
            rank++;
        }
        
        if(entryCount==0)
        {
            setColor(12,0);
            cout<<"No Scores Yet\n";
            setColor(7,0);
        }
    } else
    {
        setColor(12,0);
        cout<<"No Leaderboard File Found\n";
        setColor(7,0);
    }
    
    setColor(11,0);
    cout<<"\n========================================\n";
    setColor(7,0);
    system("pause");
}

//instruction
void showInstructions()
{
    clearScreen();
    setColor(11,0);
    cout<<"\n========================================================\n";
    cout<<"                    GAME INSTRUCTIONS\n";
    cout << "========================================================\n" << endl;
    cout<<"1:PLace Your Ship On The Board\n";
    cout<<"2:You and Computer take turns firing shots\n";
    cout<<"3:'O' MISS , 'X' means HIT\n";
    cout<<"4:Sink all enemy ships to win!\n";
    cout<<"5:Your Score is Based on accuracy and Speed \n";
    cout<<"==================================================================\n";
    system("pause");
}


//player vs player
void vsPlayer(string player1Name,string player2Name)
{
    clearScreen();

    initializeBoard(player1Board);
    
    initializeBoard(player2Board);

    initializeBoard(player1AttackBoard);

    initializeBoard(player2AttackBoard);

    initializeShipData(player1ShipRows,player1ShipCols,player1ShipHits,player1ShipVertical);
    initializeShipData(player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical);

    player1Score=0;
    player2Score=0;

    //player 1 ship place
    setPlayerShips(player1Board,player1ShipRows,player1ShipCols,player1ShipHits,player1ShipVertical,player1Name);
    clearScreen();
    setColor(12,0);
    cout<<"\n=== Pass The Device To "<<player2Name<<" === "<<endl;
    setColor(7,0);
    system("pause");

    //player 2 ship place
    setPlayerShips(player2Board,player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical,player2Name);

    int numShots = 6;

    while (!allShipsDestroyed(player1ShipHits) && !allShipsDestroyed(player2ShipHits))
    {
        // Player 1 turn
        printThreeBoards(player1AttackBoard,player2Board,player1Board,player1Name,true);
        
        setColor(14,0);
        cout<<"\n"<<player1Name<<" Score: "<<player1Score<<" | "<<player2Name<<" Score: "<<player2Score<<endl;
        setColor(7,0);

        playerAttack(player2Board,player1AttackBoard,player1Board,player1Score, 
                    player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical, 
                    player1Name,numShots,true);

        if (allShipsDestroyed(player2ShipHits)) 
        break;

        clearScreen();
        setColor(12,0);
        cout<<"\n=== Pass The Device To "<<player2Name<<" === "<<endl;
        setColor(7,0);
        system("pause");

        //player 2 turn 
        printThreeBoards(player2AttackBoard,player1Board,player2Board,player2Name,false);
        setColor(14,0);
        cout<<"\n"<<player1Name<<" Score: "<<player1Score<<" | "<<player2Name<<" Score: "<<player2Score<<endl;
        setColor(7,0);

        playerAttack(player1Board,player2AttackBoard,player2Board,player2Score, 
                    player1ShipRows,player1ShipCols, player1ShipHits,player1ShipVertical, 
                    player2Name, numShots,false);

        if (allShipsDestroyed(player1ShipHits)) 
        break;

        clearScreen();
        setColor(12,0);
        cout<<"\n=== Pass The Device To "<<player1Name<<" ==="<<endl;
        setColor(7,0);
        system("pause");
    }


    displayResult(player1Score,player2Score,player1Name,player2Name);
    
    //save leaderboard
    saveToLeaderboard(player1Name,player1Score);
    saveToLeaderboard(player2Name,player2Score);
    
    system("pause");
}

//player vs computer
void vsComputer(string playerName)
{
    clearScreen();

    initializeBoard(player1Board);

    initializeBoard(player2Board);

    initializeBoard(player1AttackBoard);

    initializeBoard(player2AttackBoard);

    initializeShipData(player1ShipRows,player1ShipCols,player1ShipHits,player1ShipVertical);
    initializeShipData(player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical);

    player1Score=0;
    player2Score=0;

    //player places ship
    setPlayerShips(player1Board,player1ShipRows,player1ShipCols,player1ShipHits,player1ShipVertical,playerName);

    //computer places ships randomly
    setRandomShips(player2Board,player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical);

    setColor(10,0);
    cout<<"\nComputer Has Placed its Ships\n";
    setColor(7,0);
    system("pause");

    int numShots=6;

    while (!allShipsDestroyed(player1ShipHits) && !allShipsDestroyed(player2ShipHits))
    {
        //player turn
        printThreeBoards(player1AttackBoard,player2Board,player1Board,playerName,true);
        
        setColor(14,0);
        cout<<"\n"<<playerName<<" Score: "<<player1Score<<" | Computer Score: "<<player2Score<<endl;
        setColor(7,0);

        
        playerAttack(player2Board,player1AttackBoard,player1Board,player1Score, 
                    player2ShipRows,player2ShipCols,player2ShipHits,player2ShipVertical, 
                    playerName,numShots,true);

        if (allShipsDestroyed(player2ShipHits)) 
        break;


        //computer turn
        computerAttack(player1Board,player2AttackBoard,player2Score, 
                      player1ShipRows,player1ShipCols,player1ShipHits,player1ShipVertical,numShots);


        if (allShipsDestroyed(player1ShipHits)) 
        break;
    }


    displayResult(player1Score,player2Score,playerName,"Computer");
    
    //save score leaderboard
    saveToLeaderboard(playerName,player1Score);
    system("pause");
}

//menu
void mainMenu()
{
    srand(time(0));   
    while(true)
    {
        clearScreen();
        setColor(11,0);
        cout<<"\n========================================================\n";
        cout<<"              BATTLESHIP GAME\n";
        cout<<"========================================================\n";
        setColor(7,0);
        
        cout<<"1. Player vs Player"<<endl;
        cout<<"2. Player vs Computer\n";
        cout<<"3. Choose Ship Color\n";
        cout<<"4. Instructions\n";
        cout<<"5. Leaderboard\n";
        cout<<"6. Exit\n";
        
        
        cout<<"\nEnter your choice: ";
        int choice;
        cin>>choice;
        

        switch(choice)
        {
            case 1: 

            {
                string player1Name,player2Name;
                cout<<"Enter Player 1 Name: ";
                cin>>player1Name;
                cout<<"Enter Player 2 Name: ";
                cin>>player2Name;
                vsPlayer(player1Name,player2Name);
                break;
            }
            case 2:

            {
                string playerName;
                cout<<"Enter Your Name: ";
                cin>>playerName;
                vsComputer(playerName);
                break;
            }
            case 3:

                chooseShipColor();
                break;
            case 4:

                showInstructions();
                break;

            case 5:

                showLeaderboard();
                break;
            case 6:

                setColor(10,0);
                cout<<"\nThanks For Playing Battleship"<<endl;
                setColor(7,0);
                return;
            default:

                setColor(12,0);
                cout<<"Invalid Choice Try Again.\n";
                setColor(7,0);
                system("pause");
        }
    }
}



//main
int main()
{
    mainMenu();
    return 0;
}