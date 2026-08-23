#include <iostream>
#include <vector>
#include <bits/stdc++.h>
class Piece
{
private:
    int index;
    int size;
    bool flag = false;
    friend std::ostream &operator<<(std::ostream &os, const Piece &p);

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
    bool isDownloaded() const
    {
        return flag;
    }
    void printInfo() const
    {
        std::cout << "Piece " << index << " | " << "Size: " << size << " | " << "Downloaded: " << (flag ? "Yes" : "No") << "\n";
    }
};
std::ostream &operator<<(std::ostream &os, const Piece &p)
{
    os << "Piece " << p.index << " | Size: " << p.size << " | Downloaded: " << (p.flag ? "Yes" : "No") << "\n";
    return os;
}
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
    int getDownloadedCount() const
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
    void printStatus() const
    {
        std::cout << "Downloaded: " << getDownloadedCount() << " / " << pieces.size() << " pieces" << std::endl;
    }
    void printAllPieces() const
    {
        for (Piece p : pieces)
        {
            std::cout << p;
        }
    }
    int getTotalCount() const
    {
        return pieces.size();
    }
};
class Torrent
{
private:
    std::string fileName;
    PieceManager pieceManager;

public:
    Torrent(std::string fileName, int totalPieces, int pieceSize)
        : pieceManager(totalPieces, pieceSize)
    {
        this->fileName = fileName;
    }
    void downloadPiece(int index)
    {
        pieceManager.markPieceDownloaded(index);
    }
    bool isComplete() const
    {
        return pieceManager.getDownloadedCount() == pieceManager.getTotalCount();
    }
    void printSummary() const
    {
        std::cout << "File: " << fileName << std::endl;
        pieceManager.printStatus();
    }
};
int main()
{
    Torrent t("movie.mp4", 10, 262144);
    std::cout << "Before downloading: " << (t.isComplete() ? "Complete" : "Incomplete") << std::endl;
    for (int i = 0; i < 5; i++)
    {
        t.downloadPiece(i);
    }
    std::cout << "After 5 pieces: " << (t.isComplete() ? "Complete" : "Incomplete") << std::endl;
    for (int i = 5; i < 10; i++)
    {
        t.downloadPiece(i);
    }
    std::cout << "After all 10: " << (t.isComplete() ? "Complete" : "Incomplete") << std::endl;
    t.printSummary();
}