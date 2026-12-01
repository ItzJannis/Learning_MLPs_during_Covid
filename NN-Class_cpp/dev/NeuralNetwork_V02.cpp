#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

//outsourcing to seperate file later
class Matrix
{
  public:
    int rows, cols;
    vector< vector<double> > data;

    Matrix(int r, int c)
    {
      rows = r; cols = c;
      for(int i=0; i<rows; i++)
      {
        data.push_back(vector<double>());
        for(int j=0; j<cols; j++)
          data[i].push_back(0);
      }
    }

    void randomize()
    {
      srand((int)time(NULL));
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] = (double) rand() / RAND_MAX;
    }

    static Matrix clone(Matrix M)
    {
      Matrix m(M.rows, M.cols);
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = M.data[i][j];
      return m;
    }

    static Matrix transpose(Matrix M)
    {
      Matrix m(M.cols, M.rows);
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = M.data[j][i];
      return m;
    }

    void print()
    {
      cout << "data =\n{" << endl;
      for(int i=0; i<rows; i++)
      {
        cout << " [";
        for(int j=0; j<cols; j++)
          cout << " " << data[i][j] << ",";
        cout << " ]," << endl;
      }
      cout << "}" << endl;
    }

    void addNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] += n;
    }

    static Matrix addNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
        for(int i=0; i<M.rows; i++)
          for(int j=0; j<M.cols; j++)
            m.data[i][j] = M.data[i][j] + n;
      return m;
    }

    void subtractNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] -= n;
    }

    static Matrix subtractNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
        for(int i=0; i<M.rows; i++)
          for(int j=0; j<M.cols; j++)
            m.data[i][j] = M.data[i][j] - n;
      return m;
    }

    void addMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols)
        {
            cout << "columns and rows of A must match columns and rows of B." << endl;
            return;
        }
        for(int i=0; i<rows; i++)
            for(int j=0; j<cols; j++)
                data[i][j] += M.data[i][j];
    }

    static Matrix addMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
        {
            cout << "columns and rows of A must match columns and rows of B." << endl;
            return m;
        }
      for(int i=0; i<A.rows; i++)
        for(int j=0; j<A.cols; j++)
          m.data[i][j] = A.data[i][j] + B.data[i][j];
      return m;
    }

    void subtractMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols)
        {
            cout << "columns and rows of A must match columns and rows of B." << endl;
            return;
        }
        for(int i=0; i<rows; i++)
            for(int j=0; j<cols; j++)
                data[i][j] -= M.data[i][j];
    }

    static Matrix subtractMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
        {
            cout << "columns and rows of A must match columns and rows of B." << endl;
            return m;
        }
      for(int i=0; i<A.rows; i++)
        for(int j=0; j<A.cols; j++)
          m.data[i][j] = A.data[i][j] - B.data[i][j];
      return m;
    }

    void scaleByNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] *= n;
    }

    static Matrix scaleByNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
        for(int i=0; i<M.rows; i++)
          for(int j=0; j<M.cols; j++)
            m.data[i][j] = M.data[i][j] * n;
      return m;
    }

    static Matrix scaleByMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
      {
          cout << "columns and rows of A must match colums and rows of B." << endl;
          return m;
      }
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = A.data[i][j] * B.data[i][j];
      return m;
    }

    static Matrix multiply(Matrix A, Matrix B)
    {
      Matrix m(A.rows, B.cols);
      if (A.cols != B.rows)
        {
            cout << "columns of A must match rows of B." << endl;
            return m;
        }
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          {
            double sum = 0;
            for(int k=0; k<A.cols; k++)
              sum += A.data[i][k] * B.data[k][j];
            m.data[i][j] = sum;
          }
      return m;
    }

    static Matrix fromVector(vector<double> vec)
    {
      Matrix m(vec.size(), 1);
        for(int i=0; i<vec.size(); i++)
          m.data[i][0] = vec[i];
      return m;
    }

    static vector<double> toVector(Matrix M)
    {
      vector<double> vec;
      for(int i=0; i<M.rows; i++)
        for(int j=0; j<M.cols; j++)
          vec.push_back(M.data[i][j]);
      return vec;
    }
};

//outsourcing to seperate file later
class NeuralNetwork
{
    //converting from java file
};

void testMatrixClass()
{
  Matrix m01(2,3);
  m01.print();

  m01.randomize();
  m01.print();

  Matrix m02 = Matrix::clone(m01);
  m02.print();

  Matrix m03 = Matrix::transpose(m02);
  m03.print();

  m03.addNumber(2.0);
  m03.print();

  Matrix m04 = Matrix::addNumber(m03, 2.0);
  m04.print();

  m04.addMatrix(m03);
  m04.print();

  Matrix m05 = Matrix::subtractMatrix(m04, m03);
  m05.print();

  m05.scaleByNumber(10.0);
  m05.print();

  Matrix m06 = Matrix::scaleByNumber(m05, 10.0);
  m06.print();

  Matrix m07(m06.rows,m06.cols);
  for(int i=0; i<m07.rows; i++)
    for(int j=0; j<m07.cols; j++)
      m07.data[i][j] = i*j;
  m07.print();

  Matrix m08 = Matrix::scaleByMatrix(m06, m07);
  m08.print();

  Matrix m09 = Matrix::transpose(m07);
  m09.print();

  Matrix m10 = Matrix::multiply(m07, m09);
  m10.print();

  vector<double> testVec1;
  testVec1.push_back(1);
  testVec1.push_back(2);
  testVec1.push_back(3);
  testVec1.push_back(4);
  testVec1.push_back(5);

  Matrix m11 = Matrix::fromVector(testVec1);
  m11.print();

  vector<double> testVec2 = Matrix::toVector(m11);
  cout << "testVec2 = " << testVec2[0] << ", " << testVec2[1] << ", " << testVec2[2] << ", " << testVec2[3] << ", " << testVec2[4] << endl;
}

void testNeuralNetworkClass()
{

}

int main()
{

  cout << "\n\n-----/START/-----" << endl;

  cout << "\n\n/testMatrixClass/" << endl;
  testMatrixClass();
  cout << "\n\n/testNeuralNetworkClass/" << endl;
  testNeuralNetworkClass();

  cout << "-----/END/-----\n\n" << endl;
  return 0;
}
