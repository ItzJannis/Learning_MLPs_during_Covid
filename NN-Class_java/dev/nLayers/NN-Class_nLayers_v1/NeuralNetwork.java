
public class NeuralNetwork
{
    public int[] nNodes;
    public int layers;
    public double learningRate;
    Matrix[] weights;
    Matrix[] bias;
    
    public NeuralNetwork(int[] nodeArr)
    {
        nNodes = nodeArr;
        layers = nNodes.length-1;
        
        learningRate = 0.1;
        
        Matrix[] weights = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            weights[i] = new Matrix(nNodes[i+1], nNodes[i]);
            weights[i].randomize();
        }
        
        Matrix[] bias = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            bias[i] = new Matrix(nNodes[i+1], 1);
            bias[i].randomize();
        }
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
        Matrix[] values = new Matrix[layers+1];
        
        values[0] = Matrix.fromArray(inputArr);
        
        for(int i=0; i<layers; i++)
        {
            values[i+1] = Matrix.multiply(weights[i], values[i]);
            values[i+1].addMatrix(bias[i]);
            
            for(int j=0; i<values[i+1].rows; j++) 
                for(int k=0; j<values[i+1].cols; k++) 
                    values[i+1].data[j][k] = alpha(values[i+1].data[j][k]);
        }
        
        
        double[] guess = Matrix.toArray(values[layers]);        
        return guess;
    }
    
    public void train(double[] inputArr, double[] targetArr)
    {
        Matrix[] values = new Matrix[layers+1];
        
        values[0] = Matrix.fromArray(inputArr);
        
        for(int i=0; i<layers; i++)
        {
            values[i+1] = Matrix.multiply(weights[i], values[i]);
            values[i+1].addMatrix(bias[i]);
            
            for(int j=0; i<values[i+1].rows; j++) 
                for(int k=0; j<values[i+1].cols; k++) 
                    values[i+1].data[j][k] = alpha(values[i+1].data[j][k]);
        }
              
        
        
        Matrix target = Matrix.fromArray(targetArr);
        
        Matrix[] errors    = new Matrix[layers];
        Matrix[] weights_t = new Matrix[layers];
        Matrix[] values_t  = new Matrix[layers+1];
        
        for(int i=layers-1; i>=0; i--)
        {
           if(i==layers-1) 
                errors[i] = Matrix.subtractMatrix(target, values[i+1]);
           else
           {
                weights_t[i+1] = Matrix.transpose(weights[i+1]);
                errors[i] = Matrix.multiply(weights_t[i+1], errors[i+1]);;
           }
           for(int j=0; i<values[i+1].rows; j++)
                for(int k=0; j<values[i+1].cols; k++)
                    values[i+1].data[j][k] = dAlpha(values[i+1].data[j][k]);
                    
           values[i+1] = Matrix.scaleByMatrix(values[i+1], errors[i]);
           values[i+1].scaleByNumber(learningRate);
           values_t[i] = Matrix.transpose(values[i]);
           
           Matrix deltaWeights = Matrix.multiply(values[i+1], values_t[i]);
           
           weights[i].addMatrix(deltaWeights);
        }
        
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
