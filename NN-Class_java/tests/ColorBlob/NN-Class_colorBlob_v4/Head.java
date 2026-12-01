import basis.*;
import java.awt.*;

public class Head extends Fenster implements KnopfLauscher
{
    private Knopf endButton, trainColButton, testColButton, resetColButton, trainPosButton, testPosButton, resetPosButton;
    private ZahlenFeld z1, z2, z3, z4, z5, z6;
    private BeschriftungsFeld text1, text2, text3, text4, label1, label2;
    
    private double[][] inputsCol;
    private double[][] targetsCol;
    
    private int[] nodesCol;
    private NeuralNetwork colNN;
    
    private double[][] inputsPos;
    private double[][] targetsPos;
    
    private int[] nodesPos;
    private NeuralNetwork posNN;
    
    public Head(){ this.initGui(); }

    public void initGui() 
    {
        this.setzeGroesse(320,300);
        this.setzeTitel("Head");
        this.setzeHintergrundFarbe(Color.DARK_GRAY);
        
        
        endButton = new Knopf("end",210,260,50,30);
        endButton.setzeKnopfLauscher(this);
        
        
        
        trainColButton = new Knopf("train",10,10,60,30);
        trainColButton.setzeKnopfLauscher(this);
        
        testColButton = new Knopf("test",10,50,60,30);
        testColButton.setzeKnopfLauscher(this);
        
        resetColButton = new Knopf("reset",107,50,60,30);
        resetColButton.setzeKnopfLauscher(this);
        
        label1 = new BeschriftungsFeld("colNN",262,10,50,60);
        label1.setzeSchriftFarbe(Color.WHITE);
        
        text1 = new BeschriftungsFeld("x",132,10,50,30);
        text1.setzeSchriftFarbe(Color.WHITE);
        
        text2 = new BeschriftungsFeld("/",194,10,50,30);
        text2.setzeSchriftFarbe(Color.WHITE);
        
        
        z1 = new ZahlenFeld(80,10,50,30);
        z1.setzeZahl(10);
        
        z2 = new ZahlenFeld(141,10,50,30);
        z2.setzeZahl(100);
        
        z3 = new ZahlenFeld(202,10,50,30);
        z3.setzeZahl(0.1);
        
        
        
        trainPosButton = new Knopf("train",10,135,60,30);
        trainPosButton.setzeKnopfLauscher(this);
        
        testPosButton = new Knopf("test",10,175,60,30);
        testPosButton.setzeKnopfLauscher(this);
        
        resetPosButton = new Knopf("reset",107,175,60,30);
        resetPosButton.setzeKnopfLauscher(this);
        
        
        label2 = new BeschriftungsFeld("posNN",262,135,50,60);
        label2.setzeSchriftFarbe(Color.WHITE);
        
        text3 = new BeschriftungsFeld("x",132,135,50,30);
        text3.setzeSchriftFarbe(Color.WHITE);
        
        text4 = new BeschriftungsFeld("/",194,135,50,30);
        text4.setzeSchriftFarbe(Color.WHITE);
        
        
        z4 = new ZahlenFeld(80,135,50,30);
        z4.setzeZahl(10);
        
        z5 = new ZahlenFeld(141,135,50,30);
        z5.setzeZahl(100);
        
        z6 = new ZahlenFeld(202,135,50,30);
        z6.setzeZahl(0.1);
        
        
        
        colorBlob2x2();
        //colorBlob3x3();
        
        initColNN();
        System.out.println("\n new color neural network \n");
        
        initPosNN();
        System.out.println("\n new position neural network \n");
    }

    public void initColNN()
    {
        //colorBlob2x2
        nodesCol = new int[7];
        nodesCol[0] = 12;
        nodesCol[1] = 24;
        nodesCol[2] = 36;
        nodesCol[3] = 36;
        nodesCol[4] = 18;
        nodesCol[5] =  8;
        nodesCol[6] =  2;
        
        //colorBlob3x3
        // nodesCol = new int[8];
        // nodesCol[0] = 27; 
        // nodesCol[1] = 54; 
        // nodesCol[2] = 81;
        // nodesCol[3] = 81;
        // nodesCol[4] = 54;
        // nodesCol[5] = 27;
        // nodesCol[6] = 12;
        // nodesCol[7] =  2;
        
        //xor
        // nodesCol = new int[3];
        // nodesCol[0] = 2;
        // nodesCol[1] = 4;
        // nodesCol[2] = 1;
        
        colNN = new NeuralNetwork(nodesCol);
    }
    
    public void initPosNN()
    {
        nodesPos = new int[7];
        nodesPos[0] = 12;
        nodesPos[1] = 24;
        nodesPos[2] = 36;
        nodesPos[3] = 36;
        nodesPos[4] = 18;
        nodesPos[5] =  8;
        nodesPos[6] =  2;
        
        posNN = new NeuralNetwork(nodesCol);
    }
    
    private void xor()
    {
        inputsCol = new double[4][2];
        inputsCol[0][0] = 0; inputsCol[0][1] = 0; 
        inputsCol[1][0] = 0; inputsCol[1][1] = 1; 
        inputsCol[2][0] = 1; inputsCol[2][1] = 0; 
        inputsCol[3][0] = 1; inputsCol[3][1] = 1; 
            
        targetsCol = new double[4][1];
        targetsCol[0][0] = 0.0;
        targetsCol[1][0] = 1.0;
        targetsCol[2][0] = 1.0;
        targetsCol[3][0] = 0.0;
    }
    
    private void colorBlob2x2()
    {
        int a = 250; //je höher a desto geringer colNN.learningRate, da die Differenz der Werte kleiner wird, deshalb müssen die Gewichte feiner eingestellt werden
        double[][][] r = new double[4][4][3];
        for(int i=0; i<r.length; i++)
           for(int j=0; j<r[i].length; j++)
              for(int k=0; k<r[i][j].length; k++)
                 r[i][j][k] = Math.random()*a;
              
        double[][] inputsCol_ = 
        {
            //inputs_[0]
            {        255, r[0][0][1], r[0][0][2],      r[0][1][0], r[0][1][1], r[0][1][2],      
              r[0][2][0], r[0][2][1], r[0][2][2],      r[0][3][0], r[0][3][1], r[0][3][2]  },
            //inputs_[1]
            { r[1][0][0], r[1][0][1], r[1][0][2],             255, r[1][1][1], r[1][1][2],      
              r[1][2][0], r[1][2][1], r[1][2][2],      r[1][3][0], r[1][3][1], r[1][3][2]  },
            //inputs_[2]
            { r[2][0][0], r[2][0][1], r[2][0][2],      r[2][1][0], r[2][1][1], r[2][1][2],
                     255, r[2][2][1], r[2][2][2],      r[2][3][0], r[2][3][1], r[2][3][2]  },
            //inputs_[3]
            { r[3][0][0], r[3][0][1], r[3][0][2],      r[3][1][0], r[3][1][1], r[3][1][2],      
              r[3][2][0], r[3][2][1], r[3][2][2],             255, r[3][3][1], r[3][3][2]  }
        };
            
        double[][] targetsCol_ = 
        {
            { 0, 0 }, //targets_[0] = oben  links
            { 0, 1 }, //targets_[1] = oben  rechts
            { 1, 0 }, //targets_[2] = unten links
            { 1, 1 }, //targets_[3] = unten rechts
        };
        
        inputsCol = inputsCol_;
        targetsCol = targetsCol_;
    }
    
    private void positionBlob2x2()
    {
        colorBlob2x2();
        double[][] inputsPos_ = new double[inputsCol.length][nodesCol[nodesCol.length-1]];
        for(int i=0; i<inputsCol.length; i++)
            inputsPos_[i] = colNN.feedForward(inputsCol[i]);
        inputsPos = inputsPos_;
    }
    
    private void colorBlob3x3()
    {
        int a = 200; //je höher a desto geringer colNN.learningRate, da die Differenz der Werte kleiner wird, deshalb müssen die Gewichte feiner eingestellt werden
        double[][][] r = new double[9][9][3];
        for(int i=0; i<r.length; i++)
           for(int j=0; j<r[i].length; j++)
              for(int k=0; k<r[i][j].length; k++)
                 r[i][j][k] = Math.random()*a;
              
        double[][] inputsCol_ = 
        {
            //inputsCol_[0]
            {        255, r[0][0][1], r[0][0][2],      r[0][1][0], r[0][1][1], r[0][1][2],      r[0][2][0], r[0][2][1], r[0][2][2],
              r[0][3][0], r[0][3][1], r[0][3][2],      r[0][4][0], r[0][4][1], r[0][4][2],      r[0][5][0], r[0][5][1], r[0][5][2], 
              r[0][6][0], r[0][6][1], r[0][6][2],      r[0][7][0], r[0][7][1], r[0][7][2],      r[0][8][0], r[0][8][1], r[0][8][2]  },
            //inputsCol_[1]
            { r[1][0][0], r[1][0][1], r[1][0][2],             255, r[1][1][1], r[1][1][2],      r[1][2][0], r[1][2][1], r[1][2][2],
              r[1][3][0], r[1][3][1], r[1][3][2],      r[1][4][0], r[1][4][1], r[1][4][2],      r[1][5][0], r[1][5][1], r[1][5][2], 
              r[1][6][0], r[1][6][1], r[1][6][2],      r[1][7][0], r[1][7][1], r[1][7][2],      r[1][8][0], r[1][8][1], r[1][8][2]  },
            //inputsCol_[2]
            { r[2][0][0], r[2][0][1], r[2][0][2],      r[2][1][0], r[2][1][1], r[2][1][2],             255, r[2][2][1], r[2][2][2],
              r[2][3][0], r[2][3][1], r[2][3][2],      r[2][4][0], r[2][4][1], r[2][4][2],      r[2][5][0], r[2][5][1], r[2][5][2], 
              r[2][6][0], r[2][6][1], r[2][6][2],      r[2][7][0], r[2][7][1], r[2][7][2],      r[2][8][0], r[2][8][1], r[2][8][2]  },
            //inputsCol_[3]
            { r[3][0][0], r[3][0][1], r[3][0][2],      r[3][1][0], r[3][1][1], r[3][1][2],      r[3][2][0], r[3][2][1], r[3][2][2],
                     255, r[3][3][1], r[3][3][2],      r[3][4][0], r[3][4][1], r[3][4][2],      r[3][5][0], r[3][5][1], r[3][5][2], 
              r[3][6][0], r[3][6][1], r[3][6][2],      r[3][7][0], r[3][7][1], r[3][7][2],      r[3][8][0], r[3][8][1], r[3][8][2]  },
            //inputsCol_[4]
            { r[4][0][0], r[4][0][1], r[4][0][2],      r[4][1][0], r[4][1][1], r[4][1][2],      r[4][2][0], r[4][2][1], r[4][2][2],
              r[4][3][0], r[4][3][1], r[4][3][2],             255, r[4][4][1], r[4][4][2],      r[4][5][0], r[4][5][1], r[4][5][2], 
              r[4][6][0], r[4][6][1], r[4][6][2],      r[4][7][0], r[4][7][1], r[4][7][2],      r[4][8][0], r[4][8][1], r[4][8][2]  },
            //inputsCol_[5]
            { r[5][0][0], r[5][0][1], r[5][0][2],      r[5][1][0], r[5][1][1], r[5][1][2],      r[5][2][0], r[5][2][1], r[5][2][2],
              r[5][3][0], r[5][3][1], r[5][3][2],      r[5][4][0], r[5][4][1], r[5][4][2],             255, r[5][5][1], r[5][5][2], 
              r[5][6][0], r[5][6][1], r[5][6][2],      r[5][7][0], r[5][7][1], r[5][7][2],      r[5][8][0], r[5][8][1], r[5][8][2]  },
            //inputsCol_[6]
            { r[6][0][0], r[6][0][1], r[0][0][2],      r[6][1][0], r[6][1][1], r[6][1][2],      r[6][2][0], r[6][2][1], r[6][2][2],
              r[6][3][0], r[6][3][1], r[0][3][2],      r[6][4][0], r[6][4][1], r[6][4][2],      r[6][5][0], r[6][5][1], r[6][5][2], 
                     255, r[6][6][1], r[0][6][2],      r[6][7][0], r[6][7][1], r[6][7][2],      r[6][8][0], r[6][8][1], r[6][8][2]  },
            //inputsCol_[7]
            { r[7][0][0], r[7][0][1], r[7][0][2],      r[7][1][0], r[7][1][1], r[7][1][2],      r[7][2][0], r[7][2][1], r[7][2][2],
              r[7][3][0], r[7][3][1], r[7][3][2],      r[7][4][0], r[7][4][1], r[7][4][2],      r[7][5][0], r[7][5][1], r[7][5][2], 
              r[7][6][0], r[7][6][1], r[7][6][2],             255, r[7][7][1], r[7][7][2],      r[7][8][0], r[7][8][1], r[7][8][2]  },
            //inputsCol_[8]
            { r[8][0][0], r[8][0][1], r[8][0][2],      r[8][1][0], r[8][1][1], r[8][1][2],      r[8][2][0], r[8][2][1], r[8][2][2],
              r[8][3][0], r[8][3][1], r[8][3][2],      r[8][4][0], r[8][4][1], r[8][4][2],      r[8][5][0], r[8][5][1], r[8][5][2], 
              r[8][6][0], r[8][6][1], r[8][6][2],      r[8][7][0], r[8][7][1], r[8][7][2],             255, r[8][8][1], r[8][8][2]  }
        };
            
        double[][] targetsCol_ = 
        {
            {   0,   0 }, //targetsCol_[0] = oben links
            {   0, 0.5 }, //targetsCol_[1] = oben mitte
            {   0,   1 }, //targetsCol_[2] = oben rechts
            { 0.5,   0 }, //targetsCol_[3] = mitte links
            { 0.5, 0.5 }, //targetsCol_[4] = mitte mitte
            { 0.5,   1 }, //targetsCol_[5] = mitte rechts
            {   1,   0 }, //targetsCol_[6] = unten links
            {   1, 0.5 }, //targetsCol_[7] = unten mitte
            {   1,   1 }, //targetsCol_[8] = unten rechts
        };
        
        inputsCol = inputsCol_;
        targetsCol = targetsCol_;
    }
    
    private void positionBlob3x3()
    {
        colorBlob3x3();
        double[][] inputsPos_ = new double[inputsCol.length][nodesCol[nodesCol.length-1]];
        for(int i=0; i<inputsCol.length; i++)
            inputsPos_[i] = colNN.feedForward(inputsCol[i]);
        inputsPos = inputsPos_;
    }
    
    
    public double[] scaleInputs(double[] inRaw, double n)
    {
        double[] inNew = new double[inRaw.length];
        for(int i=0; i<inRaw.length; i++) inNew[i] = inRaw[i] * n; 
        return inNew;
    }
    
    
    public void trainColNN(int n1, int n2)
    {
        colNN.learningRate = z3.zahl();
        for(int i=0; i<n1; i++)
        {
            for(int j=0; j<n2; j++)
            {
                int r = (int)( Math.random() * inputsCol.length );
                colNN.train(inputsCol[r], targetsCol[r]);
                //changing learning rate over time here possible
            }
            colorBlob2x2();
            //colorBlob3x3();
            //changing learning rate over time here possible
        }
        System.out.println("trained colNN "+(n1*n2)+" times with learnig rate of "+colNN.learningRate+" \n");
    }
    
    public void trainPosNN(int n1, int n2)
    {
        posNN.learningRate = z6.zahl();
        for(int i=0; i<n1; i++)
        {
            for(int j=0; j<n2; j++)
            {
                int r = (int)( Math.random() * inputsPos.length );
                posNN.train(inputsPos[r], targetsPos[r]);
                //changing learning rate over time here possible
            }
            //changing learning rate over time here possible
        }
        System.out.println("trained posNN "+(n1*n2)+" times with learnig rate of "+colNN.learningRate+" \n");
    }
    
    
    public void guessColNN()
    {
        double[] outputsCol;
        for(int i=0; i<inputsCol.length; i++)
        {
            outputsCol = colNN.feedForward(inputsCol[i]);
            System.out.println("inputsCol["+i+"] => outputsCol: ");
            for(int j=0; j<outputsCol.length; j++)
                System.out.println("        outputsCol["+j+"] = "+outputsCol[j]);
        }
    }
    
    public void guessPosNN()
    {
        double[] outputsPos;
        for(int i=0; i<inputsPos.length; i++)
        {
            outputsPos = posNN.feedForward(inputsPos[i]);
            System.out.println("inputPos["+i+"] => outputsPos: (x = "+outputsPos[0]+", y = "+outputsPos[1]+")");
            for(int j=0; j<outputsPos.length; j++)
                System.out.println("        outputsPos["+j+"] = "+outputsPos[j]);
            // for(int j=0; j<outputsPos.length; j++)
            // {
                // if(outputsPos[j] <  0.5) outputsPos[j] = 0;
                // if(outputsPos[j] >= 0.5) outputsPos[j] = 1;
            // }
            // for(int j=0; j<outputsPos.length; j++)
                // System.out.println("        outputsPos["+j+"] = "+outputsPos[j]);
        }
    }
    
    
    @Override
    public void bearbeiteKnopfDruck(Knopf k)
    {
             if (k == endButton)      this.gibFrei(); 
        else if (k == trainColButton) trainColNN(z1.ganzZahl(), z2.ganzZahl()); 
        else if (k == testColButton)  
        { 
            guessColNN(); 
            System.out.println(); 
        }
        else if (k == resetColButton) 
        { 
            initColNN(); 
            //xor();
            colorBlob2x2();
            //colorBlob3x3(); 
            System.out.println("\n new color neural network \n");
        }
        else if (k == trainPosButton) trainColNN(z4.ganzZahl(), z5.ganzZahl()); 
        else if (k == testPosButton)  
        { 
            guessPosNN(); 
            System.out.println(); 
        }
        else if (k == resetPosButton) 
        { 
            initPosNN();
            positionBlob2x2();
            //positionBlob3x3();
            System.out.println("\n new position neural network \n");
        }
    }
}
