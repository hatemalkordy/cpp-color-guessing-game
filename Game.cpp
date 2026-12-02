#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enLevelOfGame { Easy = 1, Med = 2, Hard = 3, MixLevel = 4 };
enum enOperationTybe { Add = 1, Sup = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stGameResults {
    short TotalRounds = 0;
    short RightAnswers = 0;
    short WrongAnswers = 0;
    enLevelOfGame QusLevel;
    enOperationTybe OptTybe;
    bool result;
};

int RandomNumber(int From, int To) {
    return rand() % (To - From + 1) + From;
}

enLevelOfGame GetLevelOfGame() {
    short Choosen = 0;
    do {
        cout << "Please Choose Your Level { Easy = 1, Med = 2, Hard = 3, Mix = 4 } ? ";
        cin >> Choosen;
    } while (Choosen < 1 || Choosen > 4);

    return (enLevelOfGame)Choosen;
}

enOperationTybe GetOperationOfGame() {
    short opt = 0;
    do {
        cout << "Please Choose Your Operation Type { Add = 1, Sub = 2, Mul = 3, Div = 4, Mix = 5 } ? ";
        cin >> opt;
    } while (opt < 1 || opt > 5);

    return (enOperationTybe)opt;
}

int GetRandomNumberByLevel(enLevelOfGame Level) {
    if (Level == enLevelOfGame::MixLevel) {
        Level = (enLevelOfGame)RandomNumber(1, 3);
    }

    switch (Level) {
    case enLevelOfGame::Easy:
        return RandomNumber(1, 10);
    case enLevelOfGame::Med:
        return RandomNumber(10, 100);
    case enLevelOfGame::Hard:
        return RandomNumber(100, 1000);
    default:
        return RandomNumber(1, 10);
    }
}

enOperationTybe GetOpType(enOperationTybe OpType) {
    if (OpType == enOperationTybe::MixOp) {
        return (enOperationTybe)RandomNumber(1, 4);
    }
    return OpType;
}

int Calculate(int Number1, int Number2, enOperationTybe OpType) {
    switch (OpType) {
    case enOperationTybe::Add: return Number1 + Number2;
    case enOperationTybe::Sup: return Number1 - Number2;
    case enOperationTybe::Mul: return Number1 * Number2;
    case enOperationTybe::Div: return Number1 / Number2;
    default: return Number1 + Number2;
    }
}

string GetOpSymbol(enOperationTybe OpType) {
    switch (OpType) {
    case enOperationTybe::Add: return "+";
    case enOperationTybe::Sup: return "-";
    case enOperationTybe::Mul: return "*";
    case enOperationTybe::Div: return "/";
    default: return "+";
    }
}

string GetLevelText(enLevelOfGame Level) {
    string arrLevels[4] = { "Easy", "Med", "Hard", "Mix" };
    return arrLevels[Level - 1];
}

string GetOpTypeText(enOperationTybe OpType) {
    string arrOp[5] = { "Add", "Sub", "Mul", "Div", "Mix" };
    return arrOp[OpType - 1];
}

bool GameToPlay(enLevelOfGame LevelOfGame, enOperationTybe OperationOfGame) {
    int Number1 = GetRandomNumberByLevel(LevelOfGame);
    int Number2 = GetRandomNumberByLevel(LevelOfGame);
    enOperationTybe ActualOp = GetOpType(OperationOfGame);

    int CorrectAnswer = Calculate(Number1, Number2, ActualOp);
    int PlayerAnswer = 0;

    cout << "\n" << Number1 << "\n";
    cout << Number2 << " " << GetOpSymbol(ActualOp) << "\n";
    cout << "___________\n";
    cin >> PlayerAnswer;

    if (PlayerAnswer == CorrectAnswer) {
        return true;
    } else {
        cout << "Wrong Answer :- ( \nThe Correct Answer is: " << CorrectAnswer << endl;
        return false;
    }
}

void PrintRoundResult(bool Result) {
    if (Result) {
        cout << "Player Answer Is Write\n";
        system("color 2F");
    } else {
        cout << "Player Answer Is Wrong\n";
        system("color 4F");
        cout << "\a";
    }
}

void ShowGameOverScreen(stGameResults GameResults) {
    cout << "\n---------------------------------------------------\n";
    cout << "                  G A M E   R E S U L T                    \n";
    cout << "---------------------------------------------------\n";
    cout << "Game Rounds        : " << GameResults.TotalRounds << endl;
    cout << "Right Answers      : " << GameResults.RightAnswers << endl;
    cout << "Wrong Answers      : " << GameResults.WrongAnswers << endl;
    cout << "Question Level     : " << GetLevelText(GameResults.QusLevel) << endl;
    cout << "Operation Type     : " << GetOpTypeText(GameResults.OptTybe) << endl;
    
    if (GameResults.RightAnswers >= GameResults.WrongAnswers) {
        cout << "You Pass The Test\n";
        system("color 2F");
    } else {
        cout << "You Fail In ThE Test\n";
        system("color 4F");
        cout << "\a";
    }
    cout << "---------------------------------------------------\n";
}

void ResetScreen() {
    system("cls");
    system("color 07");
}

short ReadHowManyRounds() {
    short number;
    cout << "How many rounds do you want to play? ";
    cin >> number;
    return number;
}

void StartGame() {
    char PlayAgain = 'Y';

    do {
        ResetScreen();
        stGameResults GameResults;
        GameResults.TotalRounds = ReadHowManyRounds();

        GameResults.QusLevel = GetLevelOfGame();
        GameResults.OptTybe = GetOperationOfGame();

        for (int i = 1; i <= GameResults.TotalRounds; i++) {
            cout << "\n--- Round [" << i << "] ---";

            GameResults.result = GameToPlay(GameResults.QusLevel, GameResults.OptTybe);
            PrintRoundResult(GameResults.result);

            if (GameResults.result)
                GameResults.RightAnswers++;
            else
                GameResults.WrongAnswers++;
        }
        
        ShowGameOverScreen(GameResults);

        cout << "\nDo you want to play again? [Y/N]: ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main() {
    srand((unsigned)time(NULL));

    StartGame();

    return 0;
}