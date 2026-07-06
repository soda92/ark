/*
    SPDX-FileCopyrightText: 2026 Antigravity
    SPDX-License-Identifier: BSD-2-Clause
*/

#include "extractiondialog.h"
#include <QDir>
#include <QTemporaryDir>
#include <QTest>

using namespace Kerfuffle;

class ExtractionDialogTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testSubfolderCreation();
};

void ExtractionDialogTest::testSubfolderCreation()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    ExtractionDialog *dialog = new ExtractionDialog();
    QVERIFY(dialog);
    dialog->show();
    QCoreApplication::processEvents();

    // Set destination URL to the temp dir.
    dialog->setCurrentUrl(QUrl::fromLocalFile(tempDir.path()));

    // Wait until KFileWidget has resolved the new directory.
    auto *fileWidget = dialog->findChild<KFileWidget *>();
    QVERIFY(fileWidget);
    for (int i = 0; i < 100 && fileWidget->baseUrl().toLocalFile() != tempDir.path(); ++i) {
        QTest::qWait(50);
    }

    // Test Case 1: Extract to subfolder is checked (extract = true)
    // Even if m_extractSingleFolder is true, it should create the subfolder.
    dialog->setExtractSingleFolder(true);
    dialog->setExtractToSubfolder(true);
    dialog->setSubfolder(QStringLiteral("custom_subfolder_name"));

    QCOMPARE(dialog->extractToSubfolder(), true);
    QCOMPARE(dialog->subfolder(), QStringLiteral("custom_subfolder_name"));

    // Call slotAccepted() via Qt meta object system to trigger validation and mkdir.
    QVERIFY(QMetaObject::invokeMethod(dialog, "slotAccepted"));

    // Verify destinationDirectory() returns the path with subfolder appended.
    QUrl expectedDest = QUrl::fromLocalFile(QDir(tempDir.path()).filePath(QStringLiteral("custom_subfolder_name")));
    QCOMPARE(dialog->destinationDirectory(), expectedDest);

    // Verify the folder was actually created on disk.
    QString expectedPath = expectedDest.toLocalFile();
    QVERIFY(QDir(expectedPath).exists());

    delete dialog;
}

QTEST_MAIN(ExtractionDialogTest)
#include "extractiondialogtest.moc"
