#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QtTest>

#include "io/FileSystemReader.h"

class FileSystemReaderTest : public QObject {
    Q_OBJECT

private slots:
    void readFileReturnsContent();
    void readFileLinesReturnsRange();
};

void FileSystemReaderTest::readFileReturnsContent() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString path = dir.filePath(QStringLiteral("sample.txt"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("hello\nworld\n");
    file.close();

    FileSystemReader reader;
    const QVariantMap result = reader.readFile(path);

    QVERIFY(result.value(QStringLiteral("success")).toBool());
    QVERIFY(result.value(QStringLiteral("content")).toString().contains(QStringLiteral("hello")));
}

void FileSystemReaderTest::readFileLinesReturnsRange() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString path = dir.filePath(QStringLiteral("lines.txt"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("1\n2\n3\n4\n");
    file.close();

    FileSystemReader reader;
    const QVariantMap result = reader.readFileLines(path, 2, 3);

    QVERIFY(result.value(QStringLiteral("success")).toBool());
    QCOMPARE(result.value(QStringLiteral("content")).toString(), QStringLiteral("2\n3"));
}

QTEST_MAIN(FileSystemReaderTest)
#include "test_filesystem_reader.moc"
