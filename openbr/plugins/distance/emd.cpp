#include <openbr/plugins/openbr_internal.h>
#include <opencv2/imgproc/imgproc.hpp>

using namespace cv;

namespace br
{

/*!
 * \ingroup distances
 * \brief Computes Earth Mover's Distance
 * \author Scott Klum \cite sklum
 * \brief https://www.cs.duke.edu/~tomasi/papers/rubner/rubnerTr98.pdf
 */
class EMDDistance : public UntrainableDistance
{
    Q_OBJECT

    Q_ENUMS(Metric)
    Q_PROPERTY(Metric metric READ get_metric WRITE set_metric RESET reset_metric STORED false)

public:
    enum Metric { L1 = DIST_L1,
                  L2 = DIST_L2,
                  C = DIST_C };

private:
    BR_PROPERTY(Metric, metric, L2)

    float compare(const Template &a, const Template &b) const
    {
        Mat ma, mb;
        a.m().convertTo(ma, CV_32F);
        b.m().convertTo(mb, CV_32F);

        const int dims_a = ma.rows > 1 ? 3 : 2;
        const int dims_b = mb.rows > 1 ? 3 : 2;

        Mat sig_a(ma.rows*ma.cols, dims_a, CV_32FC1);
        Mat sig_b(mb.rows*mb.cols, dims_b, CV_32FC1);

        for (int i=0; i<ma.rows; i++) {
            for (int j=0; j<ma.cols; j++) {
                sig_a.at<float>(i*ma.cols+j,0) = ma.at<float>(i,j);
                sig_a.at<float>(i*ma.cols+j,1) = j;
                if (dims_a == 3) sig_a.at<float>(i*ma.cols+j,2) = i;
            }
        }

        for (int i=0; i<mb.rows; i++) {
            for (int j=0; j<mb.cols; j++) {
                sig_b.at<float>(i*mb.cols+j,0) = mb.at<float>(i,j);
                sig_b.at<float>(i*mb.cols+j,1) = j;
                if (dims_b == 3) sig_b.at<float>(i*mb.cols+j,2) = i;
            }
        }

        return EMD(sig_a,sig_b,metric);
    }
};

BR_REGISTER(Distance, EMDDistance)

} // namespace br

#include "distance/emd.moc"
