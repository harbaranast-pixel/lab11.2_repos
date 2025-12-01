#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_11.2/lab_11_2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest112
{
	TEST_CLASS(UnitTest112)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			string s = "amazing day(really sunny and hot)";
			int result = DeleteBrackets(s);

			Assert::AreEqual(0, result);
			Assert::AreEqual(string("amazing day"), s);
		}
	};
}
