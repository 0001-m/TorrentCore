#include <iostream>
#include <vector>
#include <bits/stdc++.h>

class Piece
{
private:
    int index;
    int size;
    bool flag = false;

public:
    Piece(int index, int size)
    {
        this->index = index;
        this->size = size;
    }

    void markDownloaded()
    {
        if (!flag)
        {
            flag = true;
        }
    }

    bool isDownloaded()
    {
        return flag;
    }

    void printInfo()
    {
        std::cout << "Piece " << index << " | " << "Size: " << size << " | " << "Downloaded: " << (flag ? "Yes" : "No") << "\n";
    }
};

class PieceManager
{
    std::vector<Piece> pieces;

public:
    PieceManager(int totalPieces, int pieceSize)
    {
        for (int i = 0; i < totalPieces; i++)
        {
            pieces.push_back(Piece(i, pieceSize));
        }
    }
    void markPieceDownloaded(int index)
    {
        pieces[index].markDownloaded();
    }

    int getDownloadedCount()
    {
        int count = 0;
        for (Piece p : pieces)
        {
            if (p.isDownloaded())
            {
                count++;
            }
        }
        return count;
    }
    void printStatus()
    {
        std::cout << "Downloaded: " << getDownloadedCount() << " / " << pieces.size() << " pieces" << std::endl;
    }

    void printAllPieces()
    {
        for (Piece p : pieces)
        {
            p.printInfo();
        }
    }
};

int main()
{
    PieceManager pm(10, 262144);

    pm.markPieceDownloaded(2);
    pm.markPieceDownloaded(4);
    pm.markPieceDownloaded(8);

    pm.printStatus();
    pm.printAllPieces();
}