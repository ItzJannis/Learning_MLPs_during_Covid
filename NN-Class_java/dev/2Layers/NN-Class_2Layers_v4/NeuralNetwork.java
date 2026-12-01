
public class NeuralNetwork
{
    public int nInputs, nHidden, nOutputs;
    public double learningRate;
    Matrix weightsIH, weightsHO, biasH, biasO;
    
    public NeuralNetwork(int nI, int nH, int nO)
    {
        nInputs  = nI;
        nHidden  = nH;
        nOutputs = nO;
        
        learningRate = 0.1;
        
        weightsIH = new Matrix(nHidden, nInputs);
        weightsHO = new Matrix(nOutputs, nHidden);
        weightsIH.randomize();
        weightsHO.randomize();
        
        biasH = new Matrix(nHidden, 1);
        biasO = new Matrix(nOutputs, 1);
        biasH.randomize();
        biasO.randomize();
    }
    
    public double alpha(double x)
    {
        //SigmoidFunction: f(x) = 1 / ( 1 + e^(-x) )
        return (1 / (1 + Math.exp(-x)));
    }
    
    public double dAlpha(double y)
    {
        //derivative of alpha
        return (y * (1 - y) );
        //return ( alpha(y) * ( 1 - alpha(y) ) );
    }
    
    public double[] feedForward(double[] inputArr) 
    {
        Matrix input = Matrix.fromArray(inputArr);
        
        
        
        
        
        Matrix hidden = Matrix.multiply(weightsIH, input);
        hidden.addMatrix(biasH);
        
        for(int i=0; i<hidden.rows; i++) 
            for(int j=0; j<hidden.cols; j++) 
                hidden.data[i][j] = alpha(hidden.data[i][j]);
                
        Matrix output = Matrix.multiply(weightsHO, hidden);
        output.addMatrix(biasO);
        
        for(int i=0; i<output.rows; i++) 
            for(int j=0; j<output.cols; j++) 
                output.data[i][j] = alpha(output.data[i][j]);
        
                
                
        
        double[] guess = Matrix.toArray(output);        
        return guess;
    }
    
    public void train(double[] inputArr, double[] targetArr)
    {
        Matrix input = Matrix.fromArray(inputArr);
        
        Matrix hidden = Matrix.multiply(weightsIH, input);
        hidden.addMatrix(biasH);
        
        for(int i=0; i<hidden.rows; i++) 
            for(int j=0; j<hidden.cols; j++) 
                hidden.data[i][j] = alpha(hidden.data[i][j]);
                
        Matrix output = Matrix.multiply(weightsHO, hidden);
        output.addMatrix(biasO);
        
        for(int i=0; i<output.rows; i++) 
            for(int j=0; j<output.cols; j++) 
                output.data[i][j] = alpha(output.data[i][j]);
                
        
                
        
                
        Matrix target = Matrix.fromArray(targetArr);
        
        Matrix errorO = Matrix.subtractMatrix(target, output);
        
        for(int i=0; i<output.rows; i++)
            for(int j=0; j<output.cols; j++)
                output.data[i][j] = dAlpha(output.data[i][j]);
                
        output = Matrix.scaleByMatrix(output, errorO);
        output.scaleByNumber(learningRate);        
        
        Matrix hidden_t = Matrix.transpose(hidden);
        Matrix deltaWeightsHO = Matrix.multiply(output, hidden_t);
        
        weightsHO.addMatrix(deltaWeightsHO);
        
        
        
        Matrix weightsHO_t = Matrix.transpose(weightsHO);
        Matrix errorH = Matrix.multiply(weightsHO_t, errorO);
        
        for(int i=0; i<hidden.rows; i++)
            for(int j=0; j<hidden.cols; j++)
                hidden.data[i][j] = dAlpha(hidden.data[i][j]);
                
        hidden = Matrix.scaleByMatrix(hidden, errorH);        
        output.scaleByNumber(learningRate);
        
        Matrix input_t = Matrix.transpose(input);
        Matrix deltaWeightsIH = Matrix.multiply(hidden, input_t);
        
        weightsIH.addMatrix(deltaWeightsIH);
        
        
        
        
        
        biasO.addMatrix(output);
        
        biasH.addMatrix(hidden);
    }
}
