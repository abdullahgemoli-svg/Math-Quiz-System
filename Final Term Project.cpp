// Final Term Project.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include<string>
#include <iostream>
#include <cctype>
#include<vector>
#include<iomanip>
#include <fstream>
using namespace std;


enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationsType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOP = 5 };
string GetOpTypeSymbol(enOperationsType OpType)
{
	switch (OpType)
	{
	case enOperationsType::Add:
		return "+";
	case enOperationsType::Sub:
		return "-";
	case enOperationsType::Mul:
		return "*";
	case enOperationsType::Div:
		return "/";

	default:
		return "MixOP";
	}
}
string GetQuestionLevelText(enQuestionsLevel QustionLevel)
{
	string arrQuestionLevelText[4] = { "Easy","Med","Herd","Mix" };
	return arrQuestionLevelText[QustionLevel - 1];
}
int RandomNumber(int From, int To)
{
	int random = rand() % (To - From + 1) + From;
	return random;
}
void setScreenColor(bool Right)
{
	if (Right)
		system("color 2F");
	else
	{
		system("color 4F");
		cout << "\a";
	}
}
short ReadHowManyQuestions()
{
	short NumberOfQuestion = 1;
	do
	{
		cout << "How Many Rounds 1 to 10 \n ";
		cin >> NumberOfQuestion;

	} while (NumberOfQuestion < 1 || NumberOfQuestion >10);
	return NumberOfQuestion;
}
enQuestionsLevel ReadQuestionsLevel()
{
	short QuestionLevel = 1;
	do
	{
		cout << "enter Questions Type [1] Easy ,[2] Med, [3] Hard, [4] Mix ?";
		cin >> QuestionLevel;
	} while (QuestionLevel < 1 || QuestionLevel>4);
	return (enQuestionsLevel)QuestionLevel;
}
enOperationsType ReadOpType()
{
	short OpType;
	do
	{
		cout << "Enter opration Type [1] Add, [2] Sub , [3] Mul , [4] Div, [5] MixOP ?";
		cin >> OpType;

	} while (OpType < 1 || OpType>5);
	return (enOperationsType)OpType;
}
struct stQuestion
{
	int  Number1 = 0;
	int Number2 = 0;
	enOperationsType OperationType;
	enQuestionsLevel QuestionLevel;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnsworResult = false;
};
struct stQuizz
{
	stQuestion QuestionList[100];
	short NumberOfQuestion;
	enQuestionsLevel QuestionsLevel;
	enOperationsType OpType;
	short NumberOfWrongAnswers = 0;
	short NumberOfRightAnswers = 0;
	bool ispass = false;
};
int SimpleCalculator(int Number1, int Number2, enOperationsType OpType)
{
	switch (OpType)
	{
	case enOperationsType::Add:
		return Number1 + Number2;
	case enOperationsType::Sub:
		return Number1 - Number2;
	case enOperationsType::Mul:
		return Number1 * Number2;
	case enOperationsType::Div:
		return (Number2 != 0) ? Number1 / Number2 : 0;
	}
	return Number1 + Number2;
}
enOperationsType GetRandomOperationType()
{
	return (enOperationsType)RandomNumber(1, 4);
}
stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationsType OpType)
{
	stQuestion Question;

	if (QuestionLevel == Mix)
		QuestionLevel = (enQuestionsLevel)RandomNumber(1, 3);

	if (OpType == MixOP)
		OpType = GetRandomOperationType();

	Question.OperationType = OpType;
	Question.QuestionLevel = QuestionLevel;

	switch (QuestionLevel)
	{
	case EasyLevel:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);
		break;

	case MedLevel:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);
		break;

	case HardLevel:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);
		break;
	}

	if (OpType == Div)
	{
		Question.Number2 = RandomNumber(1, 10);
		Question.Number1 = Question.Number2 * RandomNumber(1, 10);
	}
	Question.CorrectAnswer =
		SimpleCalculator(Question.Number1,
			Question.Number2,
			Question.OperationType);

	return Question;
}
void GenerateQuizzQuestions(stQuizz& Quizz)

{
	for (short Question = 0; Question < Quizz.NumberOfQuestion; Question++)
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
void PrintTheQuestion(stQuizz& Quizz, short Index)
{
	stQuestion Q = Quizz.QuestionList[Index];

	cout << "\n================================+\n";
	cout << "|        MATH QUIZ GAME          |\n";
	cout << "================================+\n\n";

	cout << "Question : " << Index + 1 << " / " << Quizz.NumberOfQuestion << "\n";
	
	cout << "Level    : "
		<< GetQuestionLevelText(Q.QuestionLevel) << "\n";
		

	cout << "Operation: ";
	switch (Q.OperationType)
	{
	case Add: cout << "Addition"; break;
	case Sub: cout << "Subtraction"; break;
	case Mul: cout << "Multiplication"; break;
	case Div: cout << "Division"; break;
	}

	cout << "\n\n----------------------------------\n\n";

	cout << "\t" << Q.Number1 << " " << GetOpTypeSymbol(Q.OperationType) << " " << Q.Number2 << " = ?\n\n";
		
	cout << "----------------------------------\n";
}
void correcThQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
	if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
	{
		Quizz.QuestionList[QuestionNumber].AnsworResult = false;
		Quizz.NumberOfWrongAnswers++;

		cout << "Worng Answer:-(";
		cout << "the right answer is :";
		cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
		cout << "\n";
	}
	else
	{
		Quizz.QuestionList[QuestionNumber].AnsworResult = true;
		Quizz.NumberOfRightAnswers++;
		cout << "Right Answer :-)\n";

	}
	cout << "\n";
	setScreenColor(Quizz.QuestionList[QuestionNumber].AnsworResult);

}
void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
	for (short QuestionsNumber = 0; QuestionsNumber < Quizz.NumberOfQuestion; QuestionsNumber++)
	{
		PrintTheQuestion(Quizz, QuestionsNumber);
		Quizz.QuestionList[QuestionsNumber].PlayerAnswer = ReadQuestionAnswer();
		correcThQuestionAnswer(Quizz, QuestionsNumber);
	}
	Quizz.ispass =
		(Quizz.NumberOfRightAnswers >
			Quizz.NumberOfWrongAnswers);
}
string GetFinalResultsText(bool pass)
{
	if (pass)
		return "PASS:-)";
	else
		return "Fail :-(";
}
void PrintQuizzResults(stQuizz Quizz)
{
	cout << "\n ";
	cout << "\t\t======================================\n\n";
	cout << "\t\tFinal  Result is " << GetFinalResultsText(Quizz.ispass) << "\n";
	cout << "\t\t======================================\n\n";
	cout << "\t\tNumber of Questions : " << Quizz.NumberOfQuestion << endl;
	cout << "\t\tQuestions Level    :  " << GetQuestionLevelText(Quizz.QuestionsLevel) << endl;
	cout << "\t\tOpType            :  " << GetOpTypeSymbol(Quizz.OpType) << endl;
	cout << "\t\tNumber of Right Answer : " << Quizz.NumberOfRightAnswers << endl;
	cout << "\t\tNumber of Wrong Answer : " << Quizz.NumberOfWrongAnswers << endl;
	cout << "\t\t======================================	\n\n";

}
void PlayMathGame()
{
	stQuizz Quizz;
	Quizz.NumberOfQuestion = ReadHowManyQuestions();
	Quizz.QuestionsLevel = ReadQuestionsLevel();
	Quizz.OpType = ReadOpType();

	GenerateQuizzQuestions(Quizz);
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
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		PlayMathGame();
		cout << "\n " << "\tDo You Want to play again ? Y \ N \n";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();
}