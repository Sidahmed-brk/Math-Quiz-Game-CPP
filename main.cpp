#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

enum MyEnum_Level
{
    Easy = 1, Med = 2, Hard = 3, MixLevel = 4
};

enum MyEnum_Operation
{
    Add = 1, Sub = 2, Mul = 3, Div = 4, Mix = 5
};

struct MyStruct_Question
{
    int Number1 = 0;
    int Number2 = 0;
    MyEnum_Level Question_Level;
    MyEnum_Operation Question_operation;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct MyStruct_Quizz
{
    MyStruct_Question  Question_List[100];
    short Number_Of_Questions;
    MyEnum_Level Question_Level;
    MyEnum_Operation OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};

int Simple_Calculator(int Number1, int Number2, MyEnum_Operation Operation) {
    switch (Operation) {
    case MyEnum_Operation::Add:
        return Number1 + Number2;
    case MyEnum_Operation::Mul:
        return Number1 * Number2;
    case MyEnum_Operation::Div:
        return Number1 / Number2;
    case MyEnum_Operation::Sub:
        return Number1 - Number2;
    default:
        return Number1 + Number2;
    }
}

string GetOpType(MyEnum_Operation OpType) {
    switch (OpType)
    {
    case MyEnum_Operation::Add:
        return "+";
    case MyEnum_Operation::Mul:
        return "*";
    case MyEnum_Operation::Sub:
        return "-";
    case MyEnum_Operation::Div:
        return "/";
    default:
        return "Mix";
    }
}

int ReadQuestionAnswer() {
    int Answer = 0;
    cin >> Answer;
    return Answer;
}

int Random_Numbers(int From, int To) {
    return rand() % (To - From + 1) + From;
}

int Read_Questions_Number() {
    short NumberOfQuestions;
    do
    {
        cout << "How many Questions do you Want: ";
        cin >> NumberOfQuestions;

    } while (NumberOfQuestions < 1 || NumberOfQuestions > 25);

    return NumberOfQuestions;
}

MyEnum_Level Read_Question_Level() {
    short Question_Level = 0;
    do
    {
        cout << "\nEnter Question Level [1:Easy] [2:Medium] [3:Hard] [4:Mix] ? ";
        cin >> Question_Level;

    } while (Question_Level < 1 || Question_Level > 4);

    return (MyEnum_Level)Question_Level;
}

MyEnum_Operation Read_OpType() {
    short Question_OpType = 0;
    do
    {
        cout << "\nEnter Operation Type [1:Add] [2:Sub] [3:Mul] [4:Div] [5:Mix] ";
        cin >> Question_OpType;

    } while (Question_OpType < 1 || Question_OpType > 5);

    return (MyEnum_Operation)Question_OpType;
}

MyEnum_Level Get_Random_Level() {
    int QuestionLevel = Random_Numbers(1, 3);
    return (MyEnum_Level)QuestionLevel;
}

MyEnum_Operation Get_Random_Operation() {
    int operation = Random_Numbers(1, 4);
    return (MyEnum_Operation)operation;
}

string GetQuestionLevelText(MyEnum_Level QuestionLevel) {
    string arrQuestionLevelText[4] = { "Easy","Med","Hard","MixLevel" };
    return arrQuestionLevelText[QuestionLevel - 1];
}

MyStruct_Question GenerateQuestion(MyEnum_Level& QuestionLevel, MyEnum_Operation& Operation) {
    MyStruct_Question Question;
    if (QuestionLevel == MyEnum_Level::MixLevel) {
        QuestionLevel = Get_Random_Level();
    }

    if (Operation == MyEnum_Operation::Mix) {
        Operation = Get_Random_Operation();
    }

    Question.Question_operation = Operation;
    Question.Question_Level = QuestionLevel;

    switch (QuestionLevel) {
    case MyEnum_Level::Easy:
        Question.Number1 = Random_Numbers(1, 10);
        Question.Number2 = Random_Numbers(1, 10);
        break;

    case MyEnum_Level::Med:
        Question.Number1 = Random_Numbers(1, 50);
        Question.Number2 = Random_Numbers(1, 50);
        break;

    case MyEnum_Level::Hard:
        Question.Number1 = Random_Numbers(50, 100);
        Question.Number2 = Random_Numbers(50, 100);
        break;
    }

    Question.CorrectAnswer = Simple_Calculator(Question.Number1, Question.Number2, Question.Question_operation);
    return Question;
}

void GenerateQuizzQuestions(MyStruct_Quizz& Quizz) {
    for (short Question = 0; Question < Quizz.Number_Of_Questions; Question++) {
        Quizz.Question_List[Question] = GenerateQuestion(Quizz.Question_Level, Quizz.OpType);
    }
}

void Print_Question(MyStruct_Quizz& Quizz, short QuestionNumber) {
    cout << "\n";
    cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.Number_Of_Questions << "] \n\n";
    cout << Quizz.Question_List[QuestionNumber].Number1 << endl;
    cout << Quizz.Question_List[QuestionNumber].Number2 << " ";
    cout << GetOpType(Quizz.Question_List[QuestionNumber].Question_operation);
    cout << "\n_________\n";
}

void CorrectTheQuestionAnswer(MyStruct_Quizz& Quizz, short QuestionNumber) {
    if (Quizz.Question_List[QuestionNumber].PlayerAnswer != Quizz.Question_List[QuestionNumber].CorrectAnswer) {
        Quizz.Question_List[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswers++;

        cout << "Wrong Answer !\nSad Face :(" << endl;
        cout << "The Right Answer is: " << Quizz.Question_List[QuestionNumber].CorrectAnswer << endl;
    }
    else
    {
        Quizz.Question_List[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswers++;
        cout << "Right Answer !\nHappy Face :)" << endl;
    }
    cout << endl;
}

void AskandCorrectQuestionListAnswer(MyStruct_Quizz& Quizz) {
    for (short QuestionNumber = 0; QuestionNumber < Quizz.Number_Of_Questions; QuestionNumber++) {
        Print_Question(Quizz, QuestionNumber);
        Quizz.Question_List[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(Quizz, QuestionNumber);
    }
    Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}

string GetFinalResultsText(bool IsPass) {
    if (IsPass) {
        return "Congratulations, you passed! :)";
    }
    else {
        return "Sorry, you did not pass. :(";
    }
}

void PrintQuizzResults(MyStruct_Quizz Quizz) {
    cout << "\n";
    cout << "_______________________________________________\n\n";
    cout << "Final Result is: " << GetFinalResultsText(Quizz.isPass) << endl;
    cout << "_______________________________________________\n\n";

    cout << "Number of Questions: " << Quizz.Number_Of_Questions << endl;
    cout << "Question Level is: " << GetQuestionLevelText(Quizz.Question_Level) << endl;
    cout << "Operation Type: " << GetOpType(Quizz.OpType) << endl;
    cout << "Number of Right Answers: " << Quizz.NumberOfRightAnswers << endl;
    cout << "Number of Wrong Answers: " << Quizz.NumberOfWrongAnswers << endl;
    cout << "_______________________________________________\n\n";
}

void Play_Math_Game() {
    MyStruct_Quizz Quizz;
    Quizz.Number_Of_Questions = Read_Questions_Number();
    Quizz.Question_Level = Read_Question_Level();
    Quizz.OpType = Read_OpType();
    GenerateQuizzQuestions(Quizz);
    AskandCorrectQuestionListAnswer(Quizz);
    PrintQuizzResults(Quizz);
}

void Reset_Screen() {
    system("cls");
    system("Color 0F");
}

void Start_Game() {
    char PlayAgain = 'Y';
    do
    {
        Reset_Screen();
        Play_Math_Game();

        cout << "\nDo you want to Play again (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    Start_Game();
}
