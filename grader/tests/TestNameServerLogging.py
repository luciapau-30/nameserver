import os
import subprocess
import tempfile
import time
import unittest

import dns.resolver

from utils.NameserverLogFileParser import NameserverLogFileParser


class TestNameServerLogging(unittest.TestCase):

    NAMESERVER_IP = "127.0.0.1"
    NAMESERVER_PORT = 9501
    NAMESERVER_DOMAIN_NAME = "video.cdn.assignment2.test"
    TEST_IPS = ["73.220.114.204", "166.238.236.185", "216.68.239.161"]

    @classmethod
    def setUpClass(cls) -> None:
        cls.resolver = dns.resolver.Resolver(configure=False)
        cls.resolver.nameservers = [cls.NAMESERVER_IP]
        cls.resolver.port = cls.NAMESERVER_PORT
        return super().setUpClass()

    def test01_ValidQueriesAreLogged(self):
        """
            Test nameserver logging for successful queries

            Description:
                Emulate sending multiple valid DNS queries and verify that the
                nameserver appends one correctly formatted log entry per query.

            @points: 5
        """
        logFilePath = self._createLogFilePath()
        ipListFile = self._createRoundRobinIpListFile()
        nameserverProcess = self._startNameServerProcess(ipListFile.name, logFilePath)
        logParser = NameserverLogFileParser(logFilePath)

        try:
            firstIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
            secondIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
            logEntries = logParser.parseNewEntries()

            self.assertEqual(len(logEntries), 2)
            self.assertEqual(logEntries[0].clientIP, self.NAMESERVER_IP)
            self.assertEqual(logEntries[0].domainName, self.NAMESERVER_DOMAIN_NAME)
            self.assertEqual(logEntries[0].answers, firstIpAddress)
            self.assertEqual(logEntries[1].clientIP, self.NAMESERVER_IP)
            self.assertEqual(logEntries[1].domainName, self.NAMESERVER_DOMAIN_NAME)
            self.assertEqual(logEntries[1].answers, secondIpAddress)
        finally:
            nameserverProcess.terminate()
            nameserverProcess.wait()
            ipListFile.close()
            os.remove(logFilePath)

    def test02_InvalidQueriesAreNotLogged(self):
        """
            Test nameserver logging for failed queries

            Description:
                Emulate sending an invalid DNS query and verify that the nameserver
                does not append a success-style log entry for it.

            @points: 5
        """
        logFilePath = self._createLogFilePath()
        ipListFile = self._createRoundRobinIpListFile()
        nameserverProcess = self._startNameServerProcess(ipListFile.name, logFilePath)
        logParser = NameserverLogFileParser(logFilePath)

        try:
            self.assertRaises(dns.resolver.NXDOMAIN, self._queryNameServer, "some.other.domain")
            self.assertEqual(logParser.parseNewEntries(), [])
        finally:
            nameserverProcess.terminate()
            nameserverProcess.wait()
            ipListFile.close()
            os.remove(logFilePath)

    def test03_LogFileIsOverwrittenOnStartup(self):
        """
            Test nameserver log file overwrite behavior

            Description:
                Pre-populate the log file with stale data, start the nameserver, and
                verify that only fresh log entries remain after servicing a valid
                query.

            @points: 5
        """
        logFilePath = self._createLogFilePath(initialContents="stale log entry\n")
        ipListFile = self._createRoundRobinIpListFile()
        nameserverProcess = self._startNameServerProcess(ipListFile.name, logFilePath)
        logParser = NameserverLogFileParser(logFilePath)

        try:
            returnedIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
            logEntries = logParser.parseNewEntries()

            self.assertEqual(len(logEntries), 1)
            self.assertEqual(logEntries[0].clientIP, self.NAMESERVER_IP)
            self.assertEqual(logEntries[0].domainName, self.NAMESERVER_DOMAIN_NAME)
            self.assertEqual(logEntries[0].answers, returnedIpAddress)
        finally:
            nameserverProcess.terminate()
            nameserverProcess.wait()
            ipListFile.close()
            os.remove(logFilePath)

    def _createRoundRobinIpListFile(self):
        ipListFile = tempfile.NamedTemporaryFile(mode="w", delete_on_close=True)
        ipListFile.writelines(ipAddress + "\n" for ipAddress in self.TEST_IPS)
        ipListFile.flush()
        return ipListFile

    def _createLogFilePath(self, initialContents=""):
        fileDescriptor, logFilePath = tempfile.mkstemp()
        os.close(fileDescriptor)
        with open(logFilePath, "w") as logFile:
            logFile.write(initialContents)
        return logFilePath

    def _startNameServerProcess(self, roundRobinIpListFilePath, logFilePath):
        nameserverProcess = subprocess.Popen([
            "./nameserver",
            "--ip", f"{self.NAMESERVER_IP}",
            "--port", f"{self.NAMESERVER_PORT}",
            "--domain", f"{self.NAMESERVER_DOMAIN_NAME}",
            "--log-file-name", f"{logFilePath}",
            "--round-robin-ip-list-file-path", f"{roundRobinIpListFilePath}"
        ])
        time.sleep(0.1)
        return nameserverProcess

    def _queryNameServer(self, domainName):
        answer = self.resolver.resolve(domainName)
        return str(next(iter(answer)))
