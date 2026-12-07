#include "Queen.h"
#include "Vector.h"
#include "Stack.h"
#define num 8
using namespace std;

void NQueenSolution::placeQueens()
{
	Stack<Queen> solu;
	Queen q(0, 0);
	do
	{
		if (N <= solu.size() || N <= q.y)
		{
			if(!solu.isEmpty()) {
				q = solu.pop();
				q.y++;
			}
		}
		else
		{
			while ((q.y < N) && (0 <= solu.find(q)))
			{
				q.y++;
				nCheck++;
			}

			if (N > q.y)
			{
				solu.push(q);
				if (N == solu.size()) {
					nSolu++;
					Vector<Queen> currentSolution;
					Stack<Queen> tempStack = solu;
					while (!tempStack.isEmpty()) {
						currentSolution.insert(tempStack.pop());
					}
					solutions.insert(currentSolution);
				}
				q.x++;
				q.y = 0;
			}
		}
	} while ((0 < q.x) || (q.y < N));
	cout << "Number of solutions for " << N << " Queens:" << nSolu << endl;
}

void NQueenSolution::showQueensPos()
{
	if (nSolu > 0)
	{
		for (int i = 0; i < nSolu; i++)
		{
			cout << "Solution No." << i + 1 << endl;
			for (int j = 0; j < N; j++)
			{
				cout << "Queen No." << j << ":(" 
					 << solutions[i][j].x << "," 
					 << solutions[i][j].y << ")" << endl;
			}
		}
	}
}

int main()
{
	NQueenSolution mySolution(num);
	mySolution.placeQueens();
	cout << "nSolu=" << mySolution.nSolu << "," << "nCheck=" << mySolution.nCheck << endl;
	mySolution.showQueensPos();
	return 0;
}
