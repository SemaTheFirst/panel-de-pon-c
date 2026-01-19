#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main(){
    srand(time(NULL));
    int N, M, i, j, guess, x, y, x2, y2, continueGame = 1, numberOfSwap = 0, numberOfBlast = 0, backup, horizontalLine=0, verticalLine=0, isValid=0;
    int goalSpot,leftCounter, rightCounter, upCounter, downCounter, totalHorizontal, totalVertical;
    char mode, modePlay, matrix[20][20];
    char matrixElements[] = {'*', '/', '+', '%', 'O'};
    
	printf("Welcome to Panel de Pon game!\n");
	
    while(isValid == 0){//checking if the dimensions are playable and not over 20
        printf("Please enter grid dimensions (Rows x Cols): ");
		scanf(" %d%d",&N, &M);
		
        if(N > 2 && N <= 20 && M > 2 && M <= 20){
            isValid = 1;
        }
        else{
            printf("Error! Dimensions must be between 3 and 20.\n");
        }
    }
    
    //Filling the matrix with empty spaces to make sure the computer doesnt display junk in the terminal
    for(i=0; i<N; i++){
        for(j=0; j<M; j++){
            matrix[i][j]= ' ';
    	}
    }  

	//Giving user the mode choice
    printf("Control(C)/Play(P): ");
    scanf(" %c", &mode);
    
    //if control mode is chosen
    if(mode == 'C' || mode == 'c'){
        for(i=N/2; i<N; i++){
            for(j=0; j<M; j++){
                printf("Please enter the %d. row %d. column element of the grid: ", i, j+1);
                scanf(" %c", &matrix[i][j]);
                while (matrix[i][j]!='/' && matrix[i][j]!='O' && matrix[i][j]!='%' && matrix[i][j]!='*' && matrix[i][j]!='+'){
    				printf("Error! Please enter a relevant response: ");
    				scanf(" %c", &matrix[i][j]);
				}
            }
        }  
    }
    
    //if play mode is chosen
    else{
        for(i=N/2; i<N; i++){
            for(j=0; j<M; j++){
                int guess = rand() % 5;
                matrix[i][j] = matrixElements[guess];
            }
        }
    }
    
    while(continueGame == 1){
    	
    	//Cleaning the terminal if the mode is 'play'
    	if(mode == 'P' || mode == 'p'){
    		system("cls");
		}
		
        for(j=0; j<M; j++){//writing the matrix in the terminal
            printf("---");
        }
        printf("\n");

        for(i=0; i<N; i++){
            
            for(j=0; j<M; j++){
                printf("[%c]", matrix[i][j]); //writing every element inside []
            }
            printf("\n");
        }

        for(j=0; j<M; j++){
            printf("---");
        }
        printf("\n");
		
		if(mode == 'C' || mode == 'c'){
			printf("Total number of swaps: %d\nTotal number of blasts: %d\n", numberOfSwap, numberOfBlast);//writing the total number of swaps and blasts if the mode is control
		}
    	
    	//giving user the playing choice
    	printf("Blast(B)/Swap(S)/Exit(E): ");
    	scanf(" %c", &modePlay);
    	if(modePlay == 'B' || modePlay == 'b'){
    		
    		isValid = 0;
    		
    		while(isValid ==0){
    			printf("Please enter the coordinates: ");
    			scanf(" %d%d", &x, &y);
    		
    		x = x-1; y= y-1;
    		horizontalLine = 0;verticalLine=0;
    		
    		if(x >= 0 && x < N && y >= 0 && y < M && matrix[x][y] != ' '){
                isValid = 1;//
            }
            else {
                printf("Error! The coordinate is either out of bounds or the spot is empty.\n");
                if(mode == 'P' || mode == 'p'){
                	Sleep(2000);
				}
            }
        }
    		
    		//checking the left side of the element
    		leftCounter = y-1;
    		while(leftCounter >= 0 && matrix[x][leftCounter] == matrix[x][y]){
				horizontalLine ++;
				leftCounter --;
			}
				
			//checking the right side of the element
			rightCounter = y+1;
   			while(matrix[x][rightCounter] == matrix[x][y] && rightCounter < M){
				horizontalLine++;
				rightCounter ++;
			}
				
			//checking above the element
			upCounter = x-1;
			while(matrix[upCounter][y] == matrix[x][y] && upCounter >= 0){
				verticalLine++;
				upCounter--;
			}
				
			//checking below the element
			downCounter = x+1;
			while(matrix[downCounter][y] == matrix[x][y] && downCounter < N){
				verticalLine++;
				downCounter++;
			}
				
			//checking the line is longer in which side and marking the elements that are gonna be blasted
			totalHorizontal = horizontalLine + 1;
            totalVertical = verticalLine + 1;
            
            //checking if the lines are shorter than 3, if so marking them
            if(totalHorizontal < 3){
            	horizontalLine = -1;
			}
            if(totalVertical < 3){
            	verticalLine = -1;
			}
            
            //checking if the lines are marked
            if(horizontalLine == -1 && verticalLine == -1){
                printf("Error! You need at least 3 blocks to blast.\n");
                if(mode == 'P' || mode == 'p'){
                	Sleep(2000);
				}
            }
            else{
            	
				 //if horizontal line is longer or if theyre equal
            	if(horizontalLine >= verticalLine){
                	for(i = leftCounter + 1; i < rightCounter; i++){//marking the elements to blast them
                    	matrix[x][i] = 'X';
                	}
            	}
            	
            	//if vertical line is longer
            	else{
                	for(i = upCounter + 1; i < downCounter; i++){
                    	matrix[i][y] = 'X';
                	}
            	}
				
				//blasting the marked points
				for(i=0; i<N; i++){
					for(j=0; j<M; j++){
						
						if(matrix[i][j] == 'X'){
							matrix[i][j] = ' ';
							numberOfBlast++;
						}
					}
				}
				
				//filling the empty spaces if they is any (similar to insertion sort)
				for(j=0; j<M; j++){
					goalSpot = N-1;
					for(i=N-1; i>=0; i--){
						if(matrix[i][j] !=' '){
							matrix[goalSpot][j] = matrix[i][j];
							if(i!= goalSpot){
								matrix[i][j]=' ';
							}
							goalSpot--;
						}
					}
				}
			}
		}
    	else{
    		if(modePlay == 'S' || modePlay == 's'){
    			
    			isValid = 0;
    			
    			while(isValid == 0){
    				
    				//getting the coordinates from the user
    				printf("Please enter the coordinates of the element you want to swap: ");
    				scanf(" %d%d", &x, &y);
    				
    				x = x-1; y= y-1;//turning the user's input to the number that C would understand
    				
    				printf("Please enter the coordinates of the element you want to swap with: ");
    				scanf(" %d%d", &x2, &y2);
    				
    				x2 = x2-1; y2= y2-1;
    				
    				if(x < 0 || x >= N || y < 0 || y >= M || x2 < 0 || x2 >= N || y2 < 0 || y2 >= M){//checking if the coordinates are pointing at an element inside of the matrix
    					printf("Error! Out of bounds. Please enter values between 1-%d (Row) and 1-%d (Col).\n", N, M);
					}
    				else if (matrix[x][y] == ' ' || matrix[x2][y2] == ' ') {//checking if the elements are not empty 
        				printf("Error! You cannot swap with an empty block.\n");
    				}
    				else if (x != x2) {//checking if the elements are in the same row
        				printf("Error! You can only swap within the same row.\n");
    				}
    				else if ((y - y2) != 1 && (y2 - y) != 1) {//checking if the elements are neighboring elements
        				printf("Error! You can only swap neighboring blocks.\n");
    				}
    				else{//doing the swap
    					numberOfSwap++;
    					backup = matrix[x2][y2];
    					matrix[x2][y2] = matrix[x][y];
    					matrix[x][y] = backup;
    					
    					isValid = 1;//swap is successfully made and now we can get out of the while loop
					}
				}
    			
    			if(mode == 'P' || mode == 'p'){
    				system("cls");//cleaning the terminal
    				
    				printf("\n"); //writing the matrix in boxes for better display
        			for(j=0; j<M; j++){
            			printf("---");
        			}
        			printf("\n");

        			for(i=0; i<N; i++){
            			for(j=0; j<M; j++){
                			printf("[%c]", matrix[i][j]); 
            			}
            			printf("\n");
        			}
        			for(j=0; j<M; j++){
            			printf("---");
        			}
        			printf("\n");
        			
					printf("Loading...\n");
					Sleep(2000); //making the program wait a little before the new row is added
				}
    			
    			//Pushing all the rows up to make place for the new row
    			for(i = 1; i < N; i++){
                    for(j = 0; j < M; j++){
                        matrix[i-1][j] = matrix[i][j];
                    }
                }
                
                //Generating and placing the new row
				for(j=0; j<M; j++){
					guess = rand() % 5;
                	matrix[N-1][j] = matrixElements[guess];
				}
				
			}
			else if(modePlay == 'E' || modePlay == 'e'){//if the player wants to exit
				continueGame =0;
			}
			else{
				printf("Please enter a relevant response.\n");
				if(mode == 'P' || mode == 'p'){
                	Sleep(2000);
                }
			}
		}
		isValid=0;
		i=0;
		//checking if any element is touching the first row
		while(i<M && isValid==0){
			if(matrix[0][i] != ' '){
    			continueGame = 0;
    			isValid=1;
    			printf("-------GAME OVER-------");
			}
			else i++;
		}
    }
    return 0;
}
