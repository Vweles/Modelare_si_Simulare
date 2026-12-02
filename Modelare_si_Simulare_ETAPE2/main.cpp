#include <iostream>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <ctime>

using namespace std;

double genGauss(double medie, double sigma)
{
    double val;
    do {
        double s = 0.0;
        for (int i = 1; i <= 12; i++)
            s += (double)rand() / RAND_MAX;
        val = medie + sigma * (s - 6.0);
    } while (val < 0.0);
    return val;
}

double genExp(double lambda)
{
    double u = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
    return -1.0 / lambda * log(1.0 - u);
}

int main()
{
    srand(time(NULL));

    double lamA = 0.2797;
    double lamB = 0.2067;
    double muA  = 3.4775;
    double muB  = 3.4510;

    double pA = lamA / (lamA + lamB);
    double D1_teor = 1.0 / (1.0 + lamA / muA + lamB / muB) * 100.0;
    double Trm_teor = (1.0 / (lamA + lamB)) * (lamA / muA + lamB / muB);

    long long NO = 1000000;

    cout << fixed << setprecision(4);
    cout << "Parametri Etapa 1: lamA = " << lamA << ", lamB = " << lamB
         << ", muA = " << muA << ", muB = " << muB << endl;
    cout << "Valori teoretice S = 1: D = " << D1_teor << "%, O = " << (100.0 - D1_teor)
         << "%, Trm = " << setprecision(6) << Trm_teor << endl << endl;

    cout << "VARIANTA 1: Timp de remediere exponential (NO = " << NO << ")" << endl;
    cout << "S\tDS\t\tD(%)\tO(%)\tNr\tSTr/Nr\t\tNo_est" << endl;

    for (int S = 1; S <= 20; S++)
    {
        double STf = 0.0;
        double STr = 0.0;
        double ceas = 0.0;
        int nf = S;
        int no = 0;
        long long No = 0;
        long long Nr = 0;
        double Tr = 0.0;

        double Tpo = genExp(nf * (lamA + lamB));

        do {
            bool oprire;
            if (nf == S) {
                oprire = true;
            } else if (nf == 0) {
                oprire = false;
            } else {
                oprire = (Tpo < Tr);
            }

            if (oprire)
            {
                ceas = ceas + Tpo;
                if (no > 0) {
                    Tr = Tr - Tpo;
                }
                STf = STf + nf * Tpo;
                nf--;
                no++;
                No++;

                if (no == 1) {
                    double u = (double)rand() / RAND_MAX;
                    if (u < pA) {
                        Tr = genExp(muA);
                    } else {
                        Tr = genExp(muB);
                    }
                    STr = STr + Tr;
                }
            }
            else
            {
                ceas = ceas + Tr;
                STf = STf + nf * Tr;
                nf++;
                no--;
                Nr++;

                if (no > 0) {
                    double u = (double)rand() / RAND_MAX;
                    if (u < pA) {
                        Tr = genExp(muA);
                    } else {
                        Tr = genExp(muB);
                    }
                    STr = STr + Tr;
                }
            }

            if (nf > 0) {
                Tpo = genExp(nf * (lamA + lamB));
            }

        } while (No < NO);

        double DS = ceas;
        double D = STf / (DS * S) * 100.0;
        double O = STr / DS * 100.0;
        double Trm_sim = STr / Nr;
        double No_est = STf * (lamA + lamB);

        cout << S << "\t" << setprecision(2) << DS << "\t"
             << D << "\t" << O << "\t" << Nr << "\t"
             << setprecision(6) << Trm_sim << "\t"
             << setprecision(1) << No_est << endl;

        if (O > 90.0) {
            break;
        }
    }

    cout << endl << "VARIANTA 2 (Tema suplimentara): Timp de remediere normal (NO = " << NO << ")" << endl;
    cout << "S\tDS\t\tD(%)\tO(%)\tNr\tSTr/Nr\t\tNo_est" << endl;

    double mA = 1.0 / muA;
    double sigmaA = 1.0 / (4.0 * muA);
    double mB = 1.0 / muB;
    double sigmaB = 1.0 / (4.0 * muB);

    for (int S = 1; S <= 20; S++)
    {
        double STf = 0.0;
        double STr = 0.0;
        double ceas = 0.0;
        int nf = S;
        int no = 0;
        long long No = 0;
        long long Nr = 0;
        double Tr = 0.0;

        double Tpo = genExp(nf * (lamA + lamB));

        do {
            bool oprire;
            if (nf == S) {
                oprire = true;
            } else if (nf == 0) {
                oprire = false;
            } else {
                oprire = (Tpo < Tr);
            }

            if (oprire)
            {
                ceas = ceas + Tpo;
                if (no > 0) {
                    Tr = Tr - Tpo;
                }
                STf = STf + nf * Tpo;
                nf--;
                no++;
                No++;

                if (no == 1) {
                    double u = (double)rand() / RAND_MAX;
                    if (u < pA) {
                        Tr = genGauss(mA, sigmaA);
                    } else {
                        Tr = genGauss(mB, sigmaB);
                    }
                    STr = STr + Tr;
                }
            }
            else
            {
                ceas = ceas + Tr;
                STf = STf + nf * Tr;
                nf++;
                no--;
                Nr++;

                if (no > 0) {
                    double u = (double)rand() / RAND_MAX;
                    if (u < pA) {
                        Tr = genGauss(mA, sigmaA);
                    } else {
                        Tr = genGauss(mB, sigmaB);
                    }
                    STr = STr + Tr;
                }
            }

            if (nf > 0) {
                Tpo = genExp(nf * (lamA + lamB));
            }

        } while (No < NO);

        double DS = ceas;
        double D = STf / (DS * S) * 100.0;
        double O = STr / DS * 100.0;
        double Trm_sim = STr / Nr;
        double No_est = STf * (lamA + lamB);

        cout << S << "\t" << setprecision(2) << DS << "\t"
             << D << "\t" << O << "\t" << Nr << "\t"
             << setprecision(6) << Trm_sim << "\t"
             << setprecision(1) << No_est << endl;

        if (O > 90.0) {
            break;
        }
    }

    return 0;
}