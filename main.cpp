//File Name: main.cpp
//Author: Kenneth Yeung
//E-Mail Address: kyeung7@go.pasadena.edu
//Assignment: Assignment 12 Chapter 7 Programming Project 5
//Description: Program takes an array from user and determines how many entries for each number there are
//Last Changed: April 13, 2023
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// Global constants
const int ROW_SIZE = 50;
const int COLUMN_SIZE = 2;

void keyboardArray(int array[][COLUMN_SIZE], int& numberUsed);
// Function to read integers from keyboard input
// I: Integers
// O: None

void fileArray(int array[][COLUMN_SIZE], int& numberUsed);
// Function to read integers from file input
// I: File name
// O: None

void sortArray(int array[][COLUMN_SIZE], int numEntries);
// Function that sorts the array in descending order from the largest number to the smallest number inputted
// I: Array
// O: None

void outputArray(int array[][COLUMN_SIZE], int numEntries);
// Function that outputs the new array
// I: None
// O: New Array


int main()
{
    int array[ROW_SIZE][COLUMN_SIZE];
    int numberUsed = 0;
    char inputMethod;

    // Ask user if they are inputting from keyboard or from file
    cout << "Enter 'k' to input from keyboard, or 'f' to input from file:" << endl;
    cin >> inputMethod;
    if (inputMethod == 'k')
    {
        keyboardArray(array, numberUsed);
    }
    else if (inputMethod == 'f')
    {
        fileArray(array, numberUsed);
    }
    else
    {
        cout << "Invalid input method." << endl;
        exit(-1);
    }

    sortArray(array, numberUsed);
    outputArray(array, numberUsed);
    return 0;
}

// Function to read integers from keyboard input
void keyboardArray(int array[][COLUMN_SIZE], int& numberUsed)
{
    cout << "Enter integers (enter any non-integer to stop): ";
    int next;
    while (cin >> next && numberUsed < ROW_SIZE)
    {
        bool found = false; // Boolean variable to keep track of whether the input integer is already in the array
        for (int i = 0; i < numberUsed; i++)
        {
            if (array[i][0] == next) // If input integer is already in the array
            {
                array[i][1]++; // Increment frequency of existing value
                found = true;
                break;
            }
        }
        if (!found) // If input integer is not already in the array
        {
            array[numberUsed][0] = next;
            array[numberUsed][1] = 1; // Set frequency count for that integer to 1
            numberUsed++;
        }
    }
}

// Function to read integers from file input
void fileArray(int array[][COLUMN_SIZE], int& numberUsed)
{
    string filename;
    cout << "Enter filename: ";
    cin >> filename;
    ifstream infile(filename);
    int next;
    while (infile >> next && numberUsed < ROW_SIZE)
    {
        bool found = false; // Boolean variable to keep track of whether the input integer is already in the array
        for (int i = 0; i < numberUsed; i++)
        {
            if (array[i][0] == next) // If input integer is already in the array
            {
                array[i][1]++; // Increment frequency of existing value
                found = true;
                break;
            }
        }
        if (!found) // If input integer is not already in the array
        {
            array[numberUsed][0] = next;
            array[numberUsed][1] = 1; // Set frequency count for that integer to 1
            numberUsed++;
        }
    }
}

// Function that sorts the array in descending order from the largest number to the smallest number inputted
void sortArray(int array[][COLUMN_SIZE], int numEntries)
{
    for (int i = 1; i < numEntries; i++)
    {
        for (int j = 0; j < numEntries - i; j++)
        {
            if (array[j][0] < array[j + 1][0]) // Checks to see if number is less than the next number
            {
                // Swap first column
                int temp = array[j][0];
                array[j][0] = array[j + 1][0];
                array[j + 1][0] = temp;
                // Swap second column
                temp = array[j][1];
                array[j][1] = array[j + 1][1];
                array[j + 1][1] = temp;

            }
        }
    }
}

// Function that outputs the new array
void outputArray(int array[][COLUMN_SIZE], int numEntries)
{
    cout << " N    Count" << endl;
    for (int i = 0; i < numEntries; i++)
    {
        cout << setw(3) << array[i][0] << right << setw(7) << array[i][1] << endl;
    }
}

/* Sample Run
Enter 'k' to input from keyboard, or 'f' to input from file:
k
Enter integers (enter any non-integer to stop):−12 3 −12 4 1 1 −12 1 −1 1 2 3 4 2 3 −12a
  N    Count
  4      2
  3      3
  2      2
  1      4
 -1      1
-12      4

Process finished with exit code 0

 */