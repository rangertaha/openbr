#include <openbr/plugins/openbr_internal.h>
#include <openbr/core/common.h>
#include <openbr/core/opencvutils.h>
#include <openbr/core/eval.h>

namespace br
{

typedef QPair<float,int> Pair;

/*!
 * \ingroup outputs
 * \brief Outputs the k-Nearest Neighbors from the gallery for each probe.
 * \author Ben Klein \cite bhklein
 */
class knnOutput : public Output
{
    Q_OBJECT

    int rowBlock, columnBlock;
    size_t headerSize, k;
    cv::Mat blockScores;
    bool started = false;

    // Best k candidates so far for each query, across column blocks
    QVector< QVector<Candidate> > neighbors;

    ~knnOutput()
    {
        if (!started)
            return;
        mergeBlock();

        QFile f(file);
        if (!f.open(QFile::ReadWrite))
            qFatal("Unable to open %s for modifying.", qPrintable(file));
        f.seek(headerSize);
        // Rows with fewer than k candidates are padded so every row has k
        const Candidate padding(std::numeric_limits<size_t>::max(), -std::numeric_limits<float>::max());
        for (int i=0; i<neighbors.size(); i++) {
            QVector<Candidate> row = neighbors[i];
            while ((size_t)row.size() < k)
                row.append(padding);
            f.write((const char*) row.data(), k * sizeof(Candidate));
        }
        f.close();
    }

    void setBlock(int rowBlock, int columnBlock)
    {
        if ((rowBlock == 0) && (columnBlock == 0)) {
            k = file.get<size_t>("k", 20);
            QFile f(file);
            if (!f.open(QFile::WriteOnly))
                qFatal("Unable to open %s for writing.", qPrintable(file));
            size_t querySize = (size_t)queryFiles.size();
            f.write((const char*) &querySize, sizeof(size_t));
            f.write((const char*) &k, sizeof(size_t));
            headerSize = 2 * sizeof(size_t);
            neighbors = QVector< QVector<Candidate> >(queryFiles.size());
            started = true;
        } else {
            mergeBlock();
        }

        this->rowBlock = rowBlock;
        this->columnBlock = columnBlock;

        int matrixRows  = std::min(static_cast<int>(queryFiles.size())-rowBlock*this->blockRows, blockRows);
        int matrixCols  = std::min(static_cast<int>(targetFiles.size())-columnBlock*this->blockCols, blockCols);

        blockScores = cv::Mat(matrixRows, matrixCols, CV_32FC1);
    }

    void setRelative(float value, int i, int j)
    {
        blockScores.at<float>(i,j) = value;
    }

    void set(float value, int i, int j)
    {
        (void) value; (void) i; (void) j;
        qFatal("Logic error.");
    }

    static bool moreSimilar(const Candidate &a, const Candidate &b)
    {
        return a.similarity > b.similarity;
    }

    void mergeBlock()
    {
        for (int i=0; i<blockScores.rows; i++) {
            const int row = rowBlock*this->blockRows+i;
            QVector<Candidate> &rowNeighbors = neighbors[row];
            for (int j=0; j<blockScores.cols; j++) {
                const int col = columnBlock*this->blockCols+j;
                if (QString(targetFiles[col]) != QString(queryFiles[row]))
                    rowNeighbors.append(Candidate((size_t)col, blockScores.at<float>(i,j)));
            }
            // Stable, so ties keep the lower target index first
            std::stable_sort(rowNeighbors.begin(), rowNeighbors.end(), moreSimilar);
            if ((size_t)rowNeighbors.size() > k)
                rowNeighbors.resize(k);
        }
    }
};

BR_REGISTER(Output, knnOutput)

} // namespace br

#include "output/knn.moc"
