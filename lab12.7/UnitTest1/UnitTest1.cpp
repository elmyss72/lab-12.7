#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.7/lab12.7.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        Node* createTestList()
        {
            Node* head = nullptr;

            head = append(head, "A", 10);
            head = append(head, "B", 8);
            head = append(head, "C", 15);
            head = append(head, "D", 6);

            return head;
        }

        TEST_METHOD(TestCountNodes)
        {
            Node* head = createTestList();

            Assert::AreEqual(4, countNodes(head));

            deleteList(head);
        }

        TEST_METHOD(TestSortList)
        {
            Node* head = createTestList();

            head = sortList(head);

            Assert::AreEqual(string("C"), head->name);
            Assert::AreEqual(15, head->points);

            deleteList(head);
        }

        TEST_METHOD(TestRemoveHalf)
        {
            Node* head = createTestList();

            head = sortList(head);
            head = removeHalf(head);

            Assert::AreEqual(2, countNodes(head));

            deleteList(head);
        }

        TEST_METHOD(TestRunCompetition)
        {
            Node* head = nullptr;

            head = append(head, "A", 10);
            head = append(head, "B", 8);
            head = append(head, "C", 15);
            head = append(head, "D", 6);

            int stages = runCompetition(head);

            Assert::AreEqual(1, countNodes(head));

            Assert::AreEqual(2, stages);

            deleteList(head);
        }
    };
}