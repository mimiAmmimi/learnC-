#include "pch.h"
#include "CppUnitTest.h"
#include "../1/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			Assert::AreEqual(0.00198688, R(1.0, 2.0), 0.000001);
		}
		TEST_METHOD(TestMethod2)
		{
			Assert::AreEqual(0.546302, S(1.0, 2.0), 0.000001);
		}
		TEST_METHOD(TestMethod3)
		{
			Assert::AreEqual(0.546302, C(1.0, 2.0), 0.000001);
		}
		TEST_METHOD(TestMethod4)
		{
			Assert::AreEqual(0.0418892, C(1.0, -2.0), 0.000001);
		}
	};
}
