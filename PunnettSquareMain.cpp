/*
Project: Punnet Square Creator 
Author: Jonathan Andrews
Assitance from: ChatGPT 
Goal: Personal Hobby Project to create a program that Creates Punnet Squares.
Inspiration: Dr. Jeff Padberg, UCA Biology Professor
Use: A starting point to create a game that lets you fill in a punnet square.
*/

//Header Files
#include <iostream>
#include <string>
#include <windows.h>
#include <cmath>


// Function Prototypes
int getNumGenes(int numGenes);
void calcHowManySquares(int numGenes, char genes[], char genes2[]);
void determineGenes(char genes[], char genes2[], int numGenes);
void makeTheCombosWork(char genes[], char genes2[], int numGenes);

// The max number of rows and columns the program can contain 
const int MAX = 20;

// The main function: calls all assisting functions and acquires the number of 
int main()
{
		//Variable Declaration
		char genes[MAX];
		char genes2[MAX];
		int numGenes = 0;
		

		// numGenes calls a function that gets the number of genes
		// purely for aesthetic reasons. 
		numGenes = getNumGenes(numGenes);

		//Determines which genes belong to which parent
		determineGenes(genes, genes2, numGenes);

		// Sleeps just to allow the user a moment 
		Sleep(1500);

		// Clears the screen so that the only thing on screen is the Punnet Square
		system("cls");

		// draws the boxes and applies the genes to them
		calcHowManySquares(numGenes, genes, genes2);
}

// Gets how many genes you want total for each parent
// was made purely to have the main look cleaner
int getNumGenes(int numGenes)
{
	std::cout << "How many genes will each parent have? (Pp = 2, PpxBe = 4, etc)" << std::endl;
	std::cout << "(From 2 to 20)" << std::endl;

	std::cin >> numGenes;

	while (numGenes < 2 || numGenes > 20)
	{
		std::cout << "Error! Number is not between 2 and 20, please try again." << std::endl;
		std::cin >> numGenes;
	}

	return numGenes;
}

// Gets the genes for each parent depending on how many the user
// requests, first by going through parent 1's, then going to parent 2's
void determineGenes(char genes[], char genes2[], int numGenes)
{
	for (int i = 0; i < numGenes; i++)
	{
		std::cout << "What is gene " << i + 1 << " of parent 1?" << std::endl;
		std::cin >> genes[i];
	}

	for (int i = 0; i < numGenes; i++)
	{
		std::cout << "What is gene " << i + 1 << " of parent 2?" << std::endl;
		std::cin >> genes2[i];
	}

}

/*
This was the only function that required assitance from ChatGPT
Originally, the logic which is showed later called for using one variable as opposed
to using two seperate ones. This caused issues when needing to increment only the column whilst 
keeping the row the same for as many times as needed for the column. While I had the right idea
with my logic, for some reason I could not wrap my head around using the code snippet I had in a way 
which allowed this. Thus I had to rely on Assistance. Otherwise, everything else is completely my own doing.
*/
void makeTheCombosWork(char genes[], char genes2[], int numGenes)
{
	//variable declaration, static to allow memory to better persist
	static int col = 0;
	static int row = 0;

	// creates another set of char arrays so that it is easier to 
	// combine and compare the two genes of each parent
	char a = genes[col]; 
	char b = genes2[row];

	// Remember: a is greater than A
	// for this reason, compares the two chars and 
	// lines them up as needed

	if (a < b)
	{
		std::cout << a << b;
	}
	else
	{
		std::cout << b << a;
	}

	// Moves to the next column ONLY
	col++;

	// Increments the row after reaching the last column to start the next set of squares, 
	// as well as resets columns to 0 for re-using it.
	if (col >= numGenes)
	{
		col = 0;
		row++;
	}

	// Catch-all logic.
	if (row >= numGenes)
	{
		col = 0;
		row++;
	}
	

	/*
	The original logic consisted of:
	for (int i = 0; i < numGenes; i++)
	{
		if (genes[i] < genes2[i])
		{
			std::cout << genes[i] << genes2[i];
		}
		else if (genes[i] > genes2[i])
		{
			std::cout << genes2[i] << genes[i];
		}
		else
		{
			std::cout << genes[i] << genes2[i];
		}
	}
	*/
}

/*
By far the most tedious part of the program, it builds the boxes for the Punnet Square.
It does so by accounting for how many total genes there are, then creating enough boxes to support 
number. The odd ASCII code was changed around to make sure the boxes look clean whenever it is pushed to the console
*/
void calcHowManySquares(int numGenes, char genes[], char genes2[])
{
	// Pushes the first gene letter to the top of the box
	std::cout << "    ";
	
	// For every other gene letter for parent 1, outputs it then puts a space to properly space the squares
	for (int i = 0; i < numGenes; i++)
	{
		std::cout << genes[i] << "     ";
	}
	
	//Starts the next portion of the box
	std::cout << std::endl;

	// Controls the rest of the boxes creation
	for (int i = 0; i < numGenes; i++)
	{
		// Realistically only needed 1 of these but for 
		// readability there is three used.

		int squares1 = 0;
		int squares2 = 0;
		int squares3 = 0;

		// needed space for clarity
		std::cout << " ";

		// Builds the top portion of the box
		while (squares1 != numGenes)
		{
			std::cout << "|-----";
			squares1++;
		}

		// Closes the box ont he right side
		std::cout << "|" << std::endl;

		// Lines up the gene of the second parent with the middle of each row's box
		std::cout << genes2[i];

		// Builds the middle portions of each boxes, while also putting the number in the boxes
		while (squares2 != numGenes)
		{
			std::cout << "| ";

			makeTheCombosWork(genes, genes2, numGenes);

			std::cout << "  ";

			squares2++;
		}

		// Finishes the box off on the right side
		std::cout << "|" << std::endl << " |";

		// Creates the bottom of the box
		while (squares3 != numGenes)
		{
			std::cout << "-----";
			squares3++;
		}

		// Extends the box a bit more to make it look clean
		for (int i = 0; i < numGenes - 1; i++)
		{
			std::cout << "-";
		}

		// The final corner piece of the bottom right of the Square
		std::cout << "|" << std::endl;

	}

	/*
	std::cout << "-----" << std::endl;
	std::cout << "|   |" << std::endl;
	std::cout << "-----" << std::endl;
	
	the code above more or less show what a box will look like. The rest of the logic is just 
	an adjustment to make that actually work.
	*/

}