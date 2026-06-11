//816044402
// DILLON GANPAT 
// COMP 1601 ASSIGNMENT #2




#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath> 



using namespace std; 


// histogram
void drawStars (double n) {
	int count;
	
	for (count=1; count<=n; count=count+1) {
		cout << "*";
	}
	
}

int main () {
	
	ifstream inputFile;
	ofstream outputFile;
	
	
	//variables from file
	string playerName, playerTeam, teamName;
	float playerMatches, playerInnings, playerRuns, playerNotouts, playerHighscore, playerHundreds, playerFifty; 
	float playerSR; 
	
	inputFile.open("t20_world_cup_2024_batting_stats.txt"); 
	if(!inputFile.is_open()) {
		cout <<"Error opening the input file. Aborting ...." << endl; 
		return 1; 
	}
	
	outputFile.open ("country_batting_stats.txt");
	if (!outputFile.is_open()) {
		cout <<"Error opening the input file. Aborting...." << endl; 
		return 1; 
	}
	
	
	//enter the name of the team
	cout <<"Please enter the name of the team you would like to get the batting statistics for: " <<endl; 
	cin >> teamName; 
	
 	
 	//variables and their decleration
    string highestScorer, secondHighestScorer, lowestScorer;
	int highestRuns = -1, secondHighestRuns = -1, lowestRuns = INT_MAX;

    int highestScore = 0, totalFifties = 0, totalHundreds = 0, playerCount = 0;
    int historicalTopRuns = 319;
    int historicalTopScore = 123;

	double average; 

    while (inputFile >> playerName) {
        if (playerName == "END") break;

        inputFile >> playerTeam >> playerMatches >> playerInnings >> playerNotouts >> playerRuns 
                  >> playerHighscore >> playerSR >> playerHundreds >> playerFifty;

        // Checks to see if the name of the team inputted by user is a name in the file. only carries out if it does. 
        if (playerTeam == teamName) {
            outputFile << playerName << " " << playerMatches << " " << playerInnings << " "
                       << playerNotouts << " " << playerRuns << " " << playerHighscore << " "
                       << playerSR << " " << playerHundreds << " " << playerFifty << endl;

            cout << playerName << ": ";
            drawStars(ceil(playerRuns / 10.0));


            playerCount= playerCount + 1; 

            // run-scorers (highest & second highest)
            if (playerRuns > highestRuns) {
                secondHighestRuns = highestRuns;
                secondHighestScorer = highestScorer;
                highestRuns = playerRuns;
                highestScorer = playerName;
            } else if (playerRuns > secondHighestRuns) {
                secondHighestRuns = playerRuns;
                secondHighestScorer = playerName;
            }

            // run-scorers (lowest) 
            if (playerRuns < lowestRuns) {
                lowestRuns = playerRuns;
                lowestScorer = playerName;
            }

            // Highest individual score
            if (playerHighscore > highestScore) {
                highestScore = playerHighscore;
            }

            // Totals for fifties and centuries: 
            totalFifties= totalFifties + playerFifty;
            totalHundreds = totalHundreds + playerHundreds;
        }
    }

    // To determine if any player was found for the specified team:
    if (playerCount == 0) {
        cout << "No players found for the specified team." << endl;
        inputFile.close();
        outputFile.close(); 
        return 1;
    }

    // everything that's supposed to be outputted:
    cout << "\nNumber of players in the team: " << playerCount << endl;
    cout << "Highest scorer: " << highestScorer << " with " << highestRuns << " runs." << endl;
    cout << "Difference from V_Kohli's highest overall runs in 2013/2014 world cup: " << (historicalTopRuns - highestRuns) << " runs" << endl;
    cout << "Second highest scorer: " << secondHighestScorer << " with " << secondHighestRuns << " runs." << endl;
    cout << "Lowest scorer: " << lowestScorer << " with " << lowestRuns << " runs." << endl;
    cout << "Highest individual score: " << highestScore << endl;
    cout << "Total fifties: " << totalFifties << endl;
    cout << "Total hundreds: " << totalHundreds << endl;
   
    cout << " Highest score's difference from BB_McCallum's highest score of 123 runs in 2012 world cup against Bangladesh: " << (historicalTopScore - highestScore) << " runs" << endl;

    
    if (playerInnings - playerNotouts > 0) {
        average = highestRuns / (playerInnings - playerNotouts);

        cout << "The highest batting average was: " << average << endl;
    } else {
        cout << "Average cannot be calculated (innings - not outs is zero)." << endl;
    }
    
    
    inputFile.close();
    outputFile.close();

    return 0;
}
