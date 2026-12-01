import java.util.*;
public class Matrix
{
    public int rows, cols;
    public double[][] data;
    
    public Matrix(int r, int c)
    {
        rows = r; cols = c;
        data = new double[rows][cols];
        for(int i=0; i<rows; i++) 
            for(int j=0; j<cols; j++) 
                data[i][j] = 0;
    }
    
    
    
    public void randomize()
    {
        for(int i=0; i<rows; i++) 
            for(int j=0; j<cols; j++) 
                data[i][j] = ( (Math.random() * 2) - 1);
    }
    
    public static Matrix clone(Matrix M)
    {
        Matrix m = new Matrix(M.rows, M.cols);
        for(int i=0; i<m.rows; i++) 
            for(int j=0; j<m.cols; j++) 
                m.data[i][j] = M.data[i][j];
        return m;
    }
    
    public static Matrix transpose(Matrix M)
    {
        Matrix m = new Matrix(M.cols, M.rows);
        for(int i=0; i<m.rows; i++) 
            for(int j=0; j<m.cols; j++) 
                m.data[i][j] = M.data[j][i];
        return m;
    }
    
    public void print()
    {
        System.out.println("data =");
        System.out.println("{");
        for(int i=0; i<rows; i++) 
        {
            System.out.print("  [");
            for(int j=0; j<cols; j++)
                System.out.print(" "+data[i][j]+",");
            System.out.println(" ]");   
        }
        System.out.println("}");
    }
    
    
    
    public void addNumber(double n)
    {
        for(int i=0; i<rows; i++) 
            for(int j=0; j<cols; j++) 
                data[i][j] += n;
    }
    
    public static Matrix addNumber(Matrix M, double n)
    {
        Matrix m = new Matrix(M.rows, M.cols);
        for(int i=0; i<M.rows; i++) 
            for(int j=0; j<M.cols; j++) 
                m.data[i][j] = M.data[i][j] + n;
        return m;
    }
    
    public void addMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols) 
      {
        System.out.println("columns and rows of A must match columns and rows of B.");
        return;
      }
      for(int i=0; i<rows; i++) 
          for(int j=0; j<cols; j++) 
              data[i][j] += M.data[i][j];
    }
    
    public static Matrix addMatrix(Matrix A, Matrix B)
    {
        if (A.rows != B.rows || A.cols != B.cols) 
        {
            System.out.println("columns and rows of A must match columns and rows of B."); 
            return null;
        }
        Matrix m = new Matrix(A.rows, A.cols);
        for(int i=0; i<A.rows; i++) 
          for(int j=0; j<A.cols; j++) 
              m.data[i][j] = A.data[i][j] + B.data[i][j];
        return m;
    }
    
    public void subtractNumber(double n)
    {
        for(int i=0; i<rows; i++) 
            for(int j=0; j<cols; j++) 
                data[i][j] -= n;
    }
    
    public static Matrix subtractNumber(Matrix M, double n)
    {
        Matrix m = new Matrix(M.rows, M.cols);
        for(int i=0; i<M.rows; i++) 
            for(int j=0; j<M.cols; j++) 
                m.data[i][j] = M.data[i][j] - n;
        return m;
    }
    
    public void subtractMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols) 
      {
        System.out.println("columns and rows of A must match columns and rows of B.");
        return;
      }
      for(int i=0; i<rows; i++) 
          for(int j=0; j<cols; j++) 
              data[i][j] -= M.data[i][j];
    }
    
    public static Matrix subtractMatrix(Matrix A, Matrix B)
    {
        if (A.rows != B.rows || A.cols != B.cols) 
        {
            System.out.println("columns and rows of A must match columns and rows of B."); 
            return null;
        }
        Matrix m = new Matrix(A.rows, A.cols);
        for(int i=0; i<A.rows; i++) 
          for(int j=0; j<A.cols; j++) 
              m.data[i][j] = A.data[i][j] - B.data[i][j];
        return m;
    }
    
    public void scaleByNumber(double n)
    {
        for(int i=0; i<rows; i++) 
            for(int j=0; j<cols; j++) 
                data[i][j] *= n;
    }
    
    public static Matrix scaleByNumber(Matrix M, double n)
    {
        Matrix m = new Matrix(M.rows, M.cols);
        for(int i=0; i<M.rows; i++) 
            for(int j=0; j<M.cols; j++) 
                m.data[i][j] = M.data[i][j] * n;
        return m;
    }
    
    public void multiply(Matrix M)
    {
        if (cols != M.rows) 
        {
            System.out.println("columns of this must match rows of M.");
            return;
        }
        // Matrix m = new Matrix(rows, M.cols);
        // for(int i=0; i<m.rows; i++) 
           // for(int j=0; j<m.cols; j++)
           // {
               // double sum = 0;
               // for(int k=0; k<cols; k++)
                 // sum += data[i][k] * M.data[k][j];
               // data[i][j] = sum;
           // }
        for(int i=0; i<rows; i++) 
            for(int j=0; j<M.cols; j++)
            {
               double sum = 0;
               for(int k=0; k<cols; k++)
                 sum += data[i][k] * M.data[k][j];
               data[i][j] = sum;
            }
    }
    
    public static Matrix multiply(Matrix A, Matrix B)
    {
        if (A.cols != B.rows) 
        {
            System.out.println("columns of A must match rows of B.");
            return null;
        }
        Matrix m = new Matrix(A.rows, B.cols);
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
    
    
    
    public static Matrix fromArray(double[] arr) 
    {
        Matrix m = new Matrix(arr.length, 1);
        for(int i=0; i<arr.length; i++) 
            m.data[i][0] = arr[i];
        return m;
    }
    
    public static double[] toArray(Matrix M) 
    {
        ArrayList<Double> arrList = new ArrayList<>();
        for(int i=0; i<M.rows; i++) 
            for(int j=0; j<M.cols; j++) 
                arrList.add(M.data[i][j]);
        double[] arr = new double[arrList.size()];
        for(int i=0; i<arrList.size(); i++) 
            arr[i] = arrList.get(i);
        return arr;
    }
}
