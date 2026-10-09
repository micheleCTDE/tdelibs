#include <tdeapplication.h>
#include <tdecmdlineargs.h>
#include <kurl.h>
#include "tdeioputsafetytest.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <unistd.h>

PutProbe::PutProbe(TDEIO::StoredTransferJob *job, bool expectError)
  : m_expectError(expectError), m_pass(false), m_error(-1)
{
  connect(job, TQ_SIGNAL(result(TDEIO::Job *)), this,
          TQ_SLOT(slotResult(TDEIO::Job *)));
}

void PutProbe::slotResult(TDEIO::Job *job)
{
  m_error = job->error();
  m_pass = m_expectError ? (m_error == TDEIO::ERR_MALFORMED_URL) : (m_error == 0);
  tqApp->quit();
}
#include "tdeioputsafetytest.moc"

static TQString escaped(const TQCString &path)
{
  static const char hex[] = "0123456789ABCDEF";
  TQString result;
  for (int i = 0; i < path.length(); ++i) {
    unsigned char c = path[i];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' ||
        c == '~' || c == '/')
      result += TQChar(c);
    else {
      result += '%';
      result += TQChar(hex[c >> 4]);
      result += TQChar(hex[c & 15]);
    }
  }
  return result;
}

static bool readEquals(const char *path, const char *expected)
{
  std::ifstream input(path, std::ios::binary);
  std::string value((std::istreambuf_iterator<char>(input)),
                    std::istreambuf_iterator<char>());
  return input.good() || input.eof() ? value == expected : false;
}

static bool checkCandidate(const char *path, bool sentinelExpected)
{
  if (sentinelExpected)
    return readEquals(path, "sentinel data");
  return access(path, F_OK) != 0;
}

int main(int argc, char **argv)
{
  const char *testCase = std::getenv("I825_TEST_CASE");
  const bool nul = testCase && std::strcmp(testCase, "nul") == 0;
  const char *sentinel = std::getenv("I825_SENTINEL");
  const bool sentinelExpected = sentinel && std::strcmp(sentinel, "yes") == 0;
  if (!testCase || (!nul && std::strcmp(testCase, "valid") != 0)) return 2;
  char cwd[4096];
  if (!getcwd(cwd, sizeof(cwd))) return 3;

  TDEApplication::disableAutoDcopRegistration();
  int appArgc = 1;
  TDECmdLineArgs::init(appArgc, argv, "tdeioputsafetytest", 0, 0, 0, 0);
  TDEApplication app(false, false);

  KURL url;
  if (nul) {
    TQCString path(cwd);
    path += "/a";
    url = KURL(TQString::fromLatin1("file://") + escaped(path) + "%00/b");
  } else {
    TQCString path(cwd);
    path += "/valid-upload.bin";
    url = KURL(TQString::fromLatin1("file://") + escaped(path));
  }
  TQByteArray payload;
  const char contents[] = "valid TDEIO upload payload";
  payload.duplicate(contents, sizeof(contents) - 1);
  TDEIO::StoredTransferJob *job = TDEIO::storedPut(payload, url, -1, true, false, false);
  PutProbe probe(job, nul);
  app.exec();
  const int errorCode = probe.errorCode();
  const bool jobPassed = probe.passed();

  bool pass = jobPassed;
  if (nul) {
    pass = pass && checkCandidate(".part", sentinelExpected) &&
        checkCandidate("a", sentinelExpected) &&
        checkCandidate("a.part", sentinelExpected);
  } else
    pass = pass && readEquals("valid-upload.bin", contents);

  std::printf("%s: TDEIO put %s, partial handling %s, sentinel %s\n",
      pass ? "PASS" : "FAIL", nul ? "rejects encoded NUL" : "writes valid file",
      std::getenv("I825_MARK_PARTIAL") ? std::getenv("I825_MARK_PARTIAL") : "unknown",
      sentinelExpected ? "present" : "absent");
  std::printf("TDEIO error code=%d\n", errorCode);
  std::printf("local path byte length=%d\n", url.localFilePathBytes().length());
  return pass ? 0 : 1;
}
