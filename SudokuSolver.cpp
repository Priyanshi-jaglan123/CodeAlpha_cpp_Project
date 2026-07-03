#include<iostream>
using namespace std;

class Sudoku{
    int row;
    int column;
    int grid[9][9];
    public:
        Sudoku() {row = 0 ; column = 0 ; grid[9][9] = {0};}
        Sudoku(int row , int column){ 
            this->row = row ;
            this->column = column;
            grid[9][9] = {0};
        }
        void input(){
            cout<<"Enter Sudoku Puzzle : "<<endl;
            int r = row ;
            int c= column ;
            for(int i =0 ;i<r;i++){
                for(int j=0 ;j<c;j++){
                    cin>>grid[i][j];
                }
            }
        }
        bool isValid(int val,int r,int c){
            // check in particular row
            for(int i=0 ; i < row;i++){
                if(grid[r][i] == val)
                    return false;
            }
            // check in particular column
            for(int i=0 ; i < column;i++){
                if(grid[i][c] == val)
                    return false;
            }  
            // check in that section  i.e. 3*3 subGrid
            int blockRow = r - r%3;
            int blockColumn = c - c%3;
            for(int i = 0;i<3;i++){
                for(int j = 0;j<3;j++){
                    if(grid[blockRow +i][blockColumn+j]== val)
                        return false;
                }
            }
            return true;
        }

        bool Solver(){
            int r,c;
            bool empty = false;
            for(r = 0;r< row ;r++){
                for(c = 0 ; c< column ; c++){
                    if(grid[r][c] == 0){
                        empty = true;
                        goto EMPTY ;
                    }
                }
            }
            EMPTY :
                if(!empty)
                    return true;

                for (int num = 1; num <= 9; num++)
                {
                    if (isValid(num,r,c))
                    {
                        grid[r][c] = num;

                        if (Solver())
                            return true;

                        // Backtracking
                        grid[r][c] = 0;
                    }
                }

        return false;
    }

    void display(){
            cout<<"Sudoku : "<<endl;
            int r = row ;
            int c= column ;
            for(int i =0 ;i<r;i++){
                for(int j=0 ;j<c;j++){
                    cout<<grid[i][j]<<" ";
                }
                cout<<endl;
            }
            cout<<endl;
        }
};
int main(){
    Sudoku s(9,9);
    s.input();
    s.Solver();
    s.display();

    return 0;
}
    // 3 0 6 5 0 8 4 0 0                
    // 5 2 0 0 0 0 0 0 0
    // 0 8 7 0 0 0 0 3 1
    // 0 0 3 0 1 0 0 8 0
    // 9 0 0 8 6 3 0 0 5
    // 0 5 0 0 9 0 6 0 0
    // 1 3 0 0 0 0 2 5 0
    // 0 0 0 0 0 0 0 7 4
    // 0 0 5 2 0 6 3 0 0  

    // Solved Sudoku:                   // 3 1 6 5 7 8 4 9 2
                                        // 5 2 9 1 3 4 7 6 8
                                        // 4 8 7 6 2 9 5 3 1
                                        // 2 6 3 4 1 5 9 8 7
                                        // 9 7 4 8 6 3 1 2 5
                                        // 8 5 1 7 9 2 6 4 3
                                        // 1 3 8 9 4 7 2 5 6
                                        // 6 9 2 3 5 1 8 7 4
                                        // 7 4 5 2 8 6 3 1 9
    
    
