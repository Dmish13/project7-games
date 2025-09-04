// Daniel Misherky
// U93099650
// This program will read a file given by the user
// and search for games that are played on a specific console
// and it will write these games to an output file.
#include <stdio.h>
#include <ctype.h> // for isspace()
#include <string.h> // for strcmp()
#define MAX_GAMES 1000 // maximum number of game in file
#define MAX_LENGTH 100 // maximum length of any string field in file
struct game // structure to hold game information
{
    char title[MAX_LENGTH]; // game title
    char genre[MAX_LENGTH]; // game genre
    int review_score; // game review score
    double used_price; // game price
    char console[MAX_LENGTH]; // game console
    char rating[MAX_LENGTH]; // game age rating

};

int search(struct game list[], int n, struct game result[], char *search_console); // initializes function to search for games
// that are played on a specific console
int read_line(char *str, int n); // initializes function to read a line of text from the user
int main()
{
    FILE *fp; // initialize file pointer
    printf("Enter file name: "); // prompt user for file name
    char filename[MAX_LENGTH]; // initialize string to hold file name
    read_line(filename, MAX_LENGTH); // calls read line function to read file name
    fp = fopen(filename, "r"); // open file for reading
    if(fp==NULL) // checks if file exists
    {
        printf("Error opening file\n");
        return 1; // if it doesn't it ends program
    }
    struct game list[MAX_GAMES]; // initialize array of game structures to hold all games in file
    struct game result[MAX_GAMES]; // initialize array of game structures to hold games that are played on a specific console
    int i=0; // initialize counter/index for games read in file
    while(!feof(fp) && !ferror(fp) && i<MAX_GAMES) // loop to read all games in file until end, error, or length exceeds maximum
    {
        if(fscanf(fp, "%[^,],%[^,],%d,%lf,%[^,],%[^\n]\n", list[i].title, list[i].genre, &list[i].review_score, &list[i].used_price, list[i].console, list[i].rating)==6) // read in game information from file
            i++; // increment counter/index for games read in file
    }
    fclose(fp); // closes file after reading
    char search_console[MAX_LENGTH]; // initialize string to hold console name
    printf("Enter the console for searching: "); // prompt user for console name
    read_line(search_console, MAX_LENGTH); // calls read line function to read console name
    int num_games = search(list, i, result, search_console); // calls search function to search for games in file that are played on said console, and returns number of games found
    FILE *output = fopen("result.csv", "w"); // writes output to a file called result.csv
    if(output==NULL) // checks if there is an error opening the output file
    {
        printf("Error opening output file\n");
        return 1; // if there is it ends program
    }
    for(int j=0; j<num_games; j++) // for loop to write all games that are played on the console to output file
    {
        fprintf(output, "%s,%s,%d,%.2lf,%s,%s\n", result[j].title, result[j].genre, result[j].review_score, result[j].used_price, result[j].console, result[j].rating);
    }
    fclose(output); // closes output file after writing
}
int search(struct game list[], int n, struct game result[], char *search_console)
{
    int count = 0; // initialize counter for number of games found
    for(int i=0; i<n; i++) // loop through all games in input file of length n
    {
        if(strcmp(list[i].console, search_console)==0) // if the console of the input file equals the console of the user input
        {
            result[count] = list[i]; // copy the game from the input file to the result array
            count++; // updates the counter for number of games found
        }
    }
    return count; // returns the number of games found
}
int read_line(char *str, int n)
{
    int ch; int i = 0; // initializes counter for number of characters read
    while(isspace(ch = getchar())); // goes through all whitespace characters until it finds a non-whitespace character
    *str++ = ch; // copies the non-whitespace character to the string
    i++; // updates the counter for number of characters read
	while ((ch = getchar()) != '\n') // loop to read all characters until it finds a newline character
    { 
		if (i < n) // if the number of characters read is less than the maximum length
        {
		    *str++= ch; // copies the character to the string
	        i++; // updates the counter for number of characters read
        }
    }
    *str = '\0';  // terminates string
    return i;  //number of characters stored
}