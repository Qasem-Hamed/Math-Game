
#include <iostream>
#include <cstdlib>  
#include<ctime>

using namespace std;

enum enQuestionsLevel { Easy = 1, Med = 2, Hard = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };

int RandNum(int from, int to)
{
    int Rand = rand() % (to - from + 1) + from;
    return Rand;
}

string GetOpTypeSymbel(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "x";
    case enOperationType::Div:
        return "/";
    case enOperationType::MixOp:
        return "Mix";
    }
}

string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
    string arrQuestionLevel[4] = {"Easy","Med","Hard","Mix"};
    return arrQuestionLevel[QuestionLevel - 1];
}

void SetScreenColor(bool Right)
{
    if (Right)
    {
        system("color 2F");
    }
    else
    {
        system("color 4F");
        cout << "\a";
    }
}

short ReadHOwManyQuestions()
{
    short NumberOfQuestions;
    do
    {
        cout << "How Many Questions do you want to answer ? ";
        cin >> NumberOfQuestions;

    } while (NumberOfQuestions < 1 || NumberOfQuestions>10);

    return NumberOfQuestions;
}

enQuestionsLevel ReadQuestionsLevel()
{
    short QuestionLevel = 0;
    do
    {
        cout << "\nEnter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel>4);

    return enQuestionsLevel(QuestionLevel);
}

enOperationType ReadOpType()
{
    short OpType;
    do
    {
        cout << "\nEnter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
        cin >> OpType;
    } while (OpType < 1 || OpType>5);

    return enOperationType(OpType);
}

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswer = 0;
    short NumberOfRightAnswers = 0;
    bool IsPass = false;
};

int SimpleCalcualtor(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType:: Sub:
        return Number1 - Number2;
    case enOperationType:: Mult:
        return Number1 * Number2;
    case enOperationType:: Div:
        return Number1 / Number2;
    default:
        return Number1 + Number2;
    }
}
enOperationType GetRandomOperationType()
{
    int Op = RandNum(1, 4);
    return enOperationType(Op);
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OpType)
{
    stQuestion Question;
    
    if (QuestionLevel == enQuestionsLevel::Mix)
    {
        QuestionLevel = enQuestionsLevel(RandNum(1, 3));
    }

    if (OpType == enOperationType::MixOp)
    {
        OpType = GetRandomOperationType();
    }

    Question.OperationType = OpType;

    switch (QuestionLevel)
    {
    case enQuestionsLevel::Easy:
        Question.Number1 = RandNum(1, 10);
        Question.Number2 = RandNum(1, 10);

        Question.CorrectAnswer = SimpleCalcualtor(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;

    case enQuestionsLevel::Med:
        Question.Number1 = RandNum(10, 50);
        Question.Number2 = RandNum(10, 50);

        Question.CorrectAnswer = SimpleCalcualtor(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;

    case enQuestionsLevel::Hard :
        Question.Number1 = RandNum(50, 100);
        Question.Number2 = RandNum(50, 100);

        Question.CorrectAnswer = SimpleCalcualtor(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;
    }
    return Question;
}

void GenerateQuizzQustions(stQuizz& Quizz)
{
    for (short Question = 0;Question < Quizz.NumberOfQuestions;Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}

int ReadQuestionAnswer()
{
    int Answer = 0;
    cin >> Answer;
    return Answer;
}

void PrintTheQuestion(stQuizz& Quizz, short QuestionNumber)
{
    cout << "\n";
    cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2<<" ";
    cout << GetOpTypeSymbel(Quizz.QuestionList[QuestionNumber].OperationType);
    cout << "\n__________" << endl;
}

void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswer++;

        cout << "Wrong Answer :-(\n";
        cout << "The Right Answer is : ";
        cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        cout << "\n";
    }
    
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswers++;

        cout << "Right Answer :-)\n";

    }
    cout << endl;

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void  AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short QuestionNumber = 0;QuestionNumber < Quizz.NumberOfQuestions;QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);

        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();

        CorrectTheQuestionAnswer(Quizz, QuestionNumber);
    }

    Quizz.IsPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswer);
}

string GetFinalResultsText(bool Pass)
{
    if (Pass)
        return "Pass :-)";
    else
        return "Fail :-(";
}

void PrintQuizzResults(stQuizz Quizz)
{
    cout << "\n";
    cout << "_____________________________________\n\n";
    cout << "Final Results is " << GetFinalResultsText(Quizz.IsPass);
    cout<< "\n_____________________________________\n\n";

    cout << "Number of Questions : " << Quizz.NumberOfQuestions << endl;
    cout << "Questions Level     : " << GetQuestionLevelText( Quizz.QuestionsLevel) << endl;
    cout << "OpType              : " << GetOpTypeSymbel(Quizz.OpType) << endl;
    cout << "Number of Right Answer : " << Quizz.NumberOfRightAnswers << endl;
    cout << "Number of Wrong Answer : " << Quizz.NumberOfWrongAnswer << endl;
    cout << "_____________________________________\n\n";
}

void PlayMathGame()
{
    stQuizz Quizz;

    Quizz.NumberOfQuestions = ReadHOwManyQuestions();
    Quizz.QuestionsLevel = ReadQuestionsLevel();
    Quizz.OpType = ReadOpType();

    GenerateQuizzQustions(Quizz);
    AskAndCorrectQuestionListAnswers(Quizz);
    PrintQuizzResults(Quizz);

}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void StartGame()
{
    char PlayAgain = 'y';

    do
    {
        ResetScreen();
        PlayMathGame();

        cout << "\nDo you want to play again ? Y/N ? ";
        cin >> PlayAgain;

    } while (PlayAgain == 'y' || PlayAgain == 'Y');
}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();
    
}

