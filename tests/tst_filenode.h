#pragma once

#include <QtTest>
#include "filenode.h"

class TestFileNode : public QObject
{
    Q_OBJECT

private slots:
    void defaultConstructor()
    {
        FileNode node;
        QVERIFY(node.name().isEmpty());
        QVERIFY(node.parent() == nullptr);
    }

    void namedConstructor()
    {
        FileNode node("test.txt", FileNode::Type::RegularFile, QVariant(42));
        QCOMPARE(node.name(), QStringLiteral("test.txt"));
        QCOMPARE(node.type(), FileNode::Type::RegularFile);
        QCOMPARE(node.userData().toInt(), 42);
    }

    void addDirectory()
    {
        FileNode root("root", FileNode::Type::Directory);
        QVERIFY(root.addDirectory("subdir"));
        QVERIFY(root.child("subdir") != nullptr);
        QCOMPARE(root.child("subdir")->type(), FileNode::Type::Directory);
    }

    void addFile()
    {
        FileNode root("root", FileNode::Type::Directory);
        QVERIFY(root.addFile("file.txt", QVariant(100)));
        QVERIFY(root.child("file.txt") != nullptr);
        QCOMPARE(root.child("file.txt")->type(), FileNode::Type::RegularFile);
        QCOMPARE(root.child("file.txt")->userData().toInt(), 100);
    }

    void childLookup()
    {
        FileNode root("root", FileNode::Type::Directory);
        root.addDirectory("dir1");
        root.addFile("file1.txt", QVariant());
        QVERIFY(root.child("dir1") != nullptr);
        QVERIFY(root.child("file1.txt") != nullptr);
        QVERIFY(root.child("nonexistent") == nullptr);
    }

    void findPath()
    {
        FileNode root("root", FileNode::Type::Directory);
        root.addDirectory("a");
        root.child("a")->addDirectory("b");
        root.child("a")->child("b")->addFile("c.txt", QVariant());

        auto *found = root.find("a/b/c.txt");
        QVERIFY(found != nullptr);
        QCOMPARE(found->name(), QStringLiteral("c.txt"));

        QVERIFY(root.find("a/b/nonexistent") == nullptr);
    }

    void parentRelationship()
    {
        FileNode root("root", FileNode::Type::Directory);
        root.addDirectory("child");
        auto *child = root.child("child");
        QVERIFY(child != nullptr);
        QCOMPARE(child->parent(), &root);
    }

    void absolutePath()
    {
        FileNode root("root", FileNode::Type::Directory);
        root.addDirectory("a");
        root.child("a")->addDirectory("b");

        auto *b = root.child("a")->child("b");
        QCOMPARE(b->absolutePath(), QStringLiteral("a/b"));
    }

    void toPreOrderList()
    {
        FileNode root("root", FileNode::Type::Directory);
        root.addDirectory("dir1");
        root.addFile("file1.txt", QVariant());

        auto list = root.toPreOrderList();
        QCOMPARE(list.size(), 3);
    }

    void equalityOperator()
    {
        FileNode root1("root", FileNode::Type::Directory);
        root1.addFile("file.txt", QVariant(10));
        FileNode root2("root", FileNode::Type::Directory);
        root2.addFile("file.txt", QVariant(10));

        auto *f1 = root1.child("file.txt");
        auto *f2 = root2.child("file.txt");
        QVERIFY(*f1 == *f2);
    }

    void inequalityOperator()
    {
        FileNode root1("root", FileNode::Type::Directory);
        root1.addFile("file.txt", QVariant(10));
        FileNode root2("root", FileNode::Type::Directory);
        root2.addFile("file.txt", QVariant(20));

        auto *f1 = root1.child("file.txt");
        auto *f2 = root2.child("file.txt");
        QVERIFY(*f1 != *f2);
    }

    void difference()
    {
        FileNode root1("root", FileNode::Type::Directory);
        root1.addDirectory("dir1");
        root1.addFile("file1.txt", QVariant());

        FileNode root2("root", FileNode::Type::Directory);
        root2.addDirectory("dir1");
        root2.addFile("file1.txt", QVariant());
        root2.addFile("file2.txt", QVariant());

        auto diff = root1.difference(&root2);
        QCOMPARE(diff.size(), 1);
        QCOMPARE(diff.first().name, QStringLiteral("file2.txt"));
    }

    void changed()
    {
        FileNode root1("root", FileNode::Type::Directory);
        root1.addFile("file.txt", QVariant(1));

        FileNode root2("root", FileNode::Type::Directory);
        root2.addFile("file.txt", QVariant(2));

        auto changes = root1.changed(&root2);
        QCOMPARE(changes.size(), 1);
        QCOMPARE(changes.first().name, QStringLiteral("file.txt"));
    }

    void fileInfoComparison()
    {
        FileNode::FileInfo a;
        a.name = "a.txt";
        a.absolutePath = "a.txt";
        a.type = FileNode::Type::RegularFile;

        FileNode::FileInfo b;
        b.name = "b.txt";
        b.absolutePath = "b.txt";
        b.type = FileNode::Type::RegularFile;

        QVERIFY(a < b);
        QVERIFY(!(b < a));
    }
};
