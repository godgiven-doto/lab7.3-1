#include "pch.h"
#include "CppUnitTest.h"
#include "../lab7.3/lab7.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LocalMinTest
{
	TEST_CLASS(LocalMinTest)
	{
	public:

		TEST_METHOD(Test_IsLocalMin)
		{
			int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; i++)
				a[i] = new int[n];

			int data[3][3] = {
				{5,6,7},
				{4,1,8},
				{9,3,2}
			};

			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					a[i][j] = data[i][j];

			Assert::IsTrue(IsLocalMin(a, n, 1, 1)); 
			Assert::IsFalse(IsLocalMin(a, n, 0, 0)); 

			for (int i = 0; i < n; i++)
				delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(Test_CountLocalMinMatrix)
		{
			int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; i++)
				a[i] = new int[n];

			
			int data[3][3] = {
				{5,6,7},
				{4,1,8},
				{9,3,2}
			};

			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					a[i][j] = data[i][j];

			int count = 0;
			CountLocalMinMatrix(a, n, 0, count);

			Assert::AreEqual(1, count); 

			for (int i = 0; i < n; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}