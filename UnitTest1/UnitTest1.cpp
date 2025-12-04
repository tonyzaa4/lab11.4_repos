#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_11.4/Lab_11.4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestCalculateDistance_Classic345)
		{
			Vershuna p1 = { 0.0, 0.0 };
			Vershuna p2 = { 3.0, 4.0 };
			double expected = 5.0;

			double actual = CalculateDistance(p1, p2);

			Assert::AreEqual(expected, actual, 0.001, L"Відстань для точок (0,0) і (3,4) має бути 5");
		}
	};
}
