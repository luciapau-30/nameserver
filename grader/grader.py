#!/usr/bin/env python3

import unittest
import logging
import re
import argparse

import os
import sys

from enum import Enum, auto
from shutil import copy

# Monkey-patch the unittest library so that it doesn't
# remove tests from the test suite after running them
unittest.BaseTestSuite._cleanup = False

logging.basicConfig(
    level=logging.DEBUG,
    format="[ %(filename)-34s ]:%(lineno)-3d  [%(levelname)4s]  %(message)s"
)

class GraderRunOptions(Enum):
    RUN_BITRATE_ADAPTATION_UNIT_TESTS = auto()
    RUN_NAMESERVER_UNIT_TESTS = auto()
    RUN_INTEGRATION_TESTS = auto()
    RUN_PART_A = auto()
    RUN_PART_B = auto()
    RUN_ALL_TESTS = auto()

class Grader:

    TESTS_DIRECTORY = "./tests"
    RESULTS_FILE_NAME = "test_results.txt"
    POINTS_PATTERN = re.compile(r"@points:\s*(\d+)")

    def __init__(self):
        self.testResultsFile = open(self.RESULTS_FILE_NAME, "w")
        self.testLoader = unittest.TestLoader()
        self.testRunner = unittest.TextTestRunner(stream=self.testResultsFile, verbosity=2, durations=True)

    def __del__(self):
        self.testResultsFile.close()

    def loadTests(self):
        unitTestSuite = self.testLoader.discover(start_dir=self.TESTS_DIRECTORY, pattern="TestNameServer*.py")
        def collectTests(testSuite):
            result = []
            def collectRecursive(suite):
                nonlocal result
                for test in suite:
                    if isinstance(test, unittest.TestSuite):
                        collectRecursive(test)
                    else:
                        result.append(test)
            collectRecursive(testSuite)
            return result
        self.allUnitTests = collectTests(unitTestSuite)

    def runTests(self):
        self.selectedUnitTests = unittest.TestSuite()
        self.selectedUnitTests.addTests(self.allUnitTests)
        self.unitTestsResults = self.testRunner.run(self.selectedUnitTests)

    def assertAllTestsWereExecuted(self):
        expectedNumExecutedTests = self.selectedUnitTests.countTestCases() 
        actualNumExecutedTests = self.unitTestsResults.testsRun 
        assert actualNumExecutedTests == expectedNumExecutedTests, "ERROR: Some tests did not run!"

    def extractTestPointsValue(self, test):
        match = self.POINTS_PATTERN.search(test._testMethodDoc)
        if not match:
            raise RuntimeError
        return int(match.group(1))

    def grade(self, testSuite, testResults):
        totalPoints = 0
        awardedPoints = 0
        failedTests = [test for test, _ in testResults.failures + testResults.errors]
        def gradeRecursive(suite):
            nonlocal totalPoints, awardedPoints
            for test in suite:
                if isinstance(test, unittest.TestSuite):
                    gradeRecursive(test)
                else:
                    testName = f"{test.__class__.__name__}.{test._testMethodName}"
                    pointsWorth = self.extractTestPointsValue(test)
                    totalPoints += pointsWorth
                    print(f"{testName:60}", end="")
                    if test not in failedTests:
                        awardedPoints += pointsWorth
                        print(f"SUCCESS (+{pointsWorth} points)")
                    else:
                        print("FAILED!")
        gradeRecursive(testSuite)
        return awardedPoints, totalPoints

    def printResults(self):

        print()
        print("-----------------")
        print("GRADING REPORT:")
        print("-----------------")
        print()
        if self.selectedUnitTests.countTestCases() > 0:
            print("Unit tests:")
            unitAwarded, unitTotal = self.grade(self.selectedUnitTests, self.unitTestsResults)
            print()
        print("-----------------")
        print("SUMMARY REPORT:")
        print("-----------------")
        if self.selectedUnitTests.countTestCases() > 0:
            print(f"Unit tests: [{unitAwarded}/{unitTotal}]")

if __name__ == "__main__":

    parser = argparse.ArgumentParser(description="Assignment 2 grader")
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument("--all", action="store_true", help="run all tests (default)")

    args = parser.parse_args()

    if not os.path.exists("../nameserver"):
        print("Invoke grader.py from within grader directory!")
        sys.exit(1)

    if not os.path.exists("../nameserver/nameserver"):
        print("Compile nameserver before testing!")
        sys.exit(1)

    # Get the student's solutions
    copy("../nameserver/nameserver", "./nameserver")

    # Grade the solutions
    grader = Grader()
    grader.loadTests()
    grader.runTests()
    grader.assertAllTestsWereExecuted()
    grader.printResults()
