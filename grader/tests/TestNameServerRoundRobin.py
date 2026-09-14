from itertools import cycle, islice
import unittest
import subprocess
import tempfile
import dns.resolver
import dns.exception

class TestNameServerRoundRobin(unittest.TestCase):

    NAMESERVER_IP = "127.0.0.1"
    NAMESERVER_PORT = 9500
    NAMESERVER_DOMAIN_NAME = "video.cdn.assignment2.test"
    NAMESERVER_LOG_FILE_NAME = "nameserver_log.txt"
    TEST_IPS = ["73.220.114.204", "166.238.236.185", "216.68.239.161"]

    @classmethod
    def setUpClass(cls) -> None:
        cls.ipListFile = tempfile.NamedTemporaryFile(mode="w", delete_on_close=True)
        cls.ipListFile.writelines(ipAddress + "\n" for ipAddress in cls.TEST_IPS)
        cls.ipListFile.flush()
        cls.nameserverProcess = cls._startNameServerProcess(cls.ipListFile.name)
        cls.resolver = dns.resolver.Resolver(configure=False)
        cls.resolver.nameservers = [f"{cls.NAMESERVER_IP}"]
        cls.resolver.port = cls.NAMESERVER_PORT
        return super().setUpClass()

    @classmethod
    def _startNameServerProcess(cls, roundRobinIpListFilePath):
        return subprocess.Popen([
            "./nameserver",
            "--ip", f"{cls.NAMESERVER_IP}",
            "--port", f"{cls.NAMESERVER_PORT}",
            "--domain", f"{cls.NAMESERVER_DOMAIN_NAME}",
            "--log-file-name", f"{cls.NAMESERVER_LOG_FILE_NAME}",
            "--round-robin-ip-list-file-path", f"{roundRobinIpListFilePath}"
        ])

    @classmethod
    def tearDownClass(cls) -> None:
        cls.nameserverProcess.terminate()
        cls.nameserverProcess.wait()
        return super().tearDownClass()

    def test01_DomainNameResolutionOk(self):
        """
            Test successful domain name resolution

            Description:
                Emulate sending a few DNS queries. Verify that the nameserver returns the
                configured IP addresses in a round-robin fashion.

            @points: 15
        """
        numRepetitions = 3
        for expectedIpAddress in islice(cycle(self.TEST_IPS), numRepetitions * len(self.TEST_IPS)):
            returnedIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
            self.assertEqual(returnedIpAddress, expectedIpAddress)

    def test02_DomainNameDoesNotExist(self):
        """
            Test failed domain name resolution (domain name does not exist)

            Description:
                Emulate sending a DNS query for a domain name that the nameserver
                cannot resolve. Verify that the nameserver responds appropriately.

            @points: 5
        """
        self.assertRaises(dns.resolver.NXDOMAIN, self._queryNameServer, "some.other.domain")

    def test03_InvalidQueriesDoNotAdvanceRoundRobinState(self):
        """
            Test round-robin state isolation for invalid queries

            Description:
                Verify that a failed DNS lookup does not consume a round-robin slot.
                The nameserver should continue with the next IP address only after a
                successful query.

            @points: 5
        """
        firstIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
        self.assertEqual(firstIpAddress, self.TEST_IPS[0])

        self.assertRaises(dns.resolver.NXDOMAIN, self._queryNameServer, "some.other.domain")

        secondIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME)
        self.assertEqual(secondIpAddress, self.TEST_IPS[1])

    def test04_DomainNameResolutionIsCaseInsensitive(self):
        """
            Test case-insensitive domain name resolution

            Description:
                DNS names are case-insensitive. Verify that the nameserver resolves an
                uppercase spelling of the configured domain.

            @points: 5
        """
        returnedIpAddress = self._queryNameServer(self.NAMESERVER_DOMAIN_NAME.upper())
        self.assertIn(returnedIpAddress, self.TEST_IPS)

    def test05_UnsupportedRecordTypeReturnsNoAnswer(self):
        """
            Test unsupported DNS record type handling

            Description:
                The assignment only requires support for A records. Verify that an
                AAAA query does not crash the nameserver and does not return an IPv6
                answer.

            @points: 5
        """
        self.assertRaises(
            (dns.resolver.NoAnswer, dns.resolver.NoNameservers, dns.exception.Timeout),
            self._queryNameServer,
            self.NAMESERVER_DOMAIN_NAME,
            "AAAA"
        )

    def _queryNameServer(self, domainName, rdtype="A"):
        answer = self.resolver.resolve(domainName, rdtype=rdtype)
        return str(next(iter(answer)))
