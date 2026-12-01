import basis.*;
import java.awt.*;

public class Head extends Fenster implements KnopfLauscher, RollbalkenLauscher, ListAuswahlLauscher 
{

    //Deklaration
    private Knopf ende, knopf1, knopf2;
    private BeschriftungsFeld label1;
    private Rollbalken rollbalken;
    private ZahlenFeld zahlenfeld;
    private ListAuswahl liste;
    private Stift stift;
    private TextFeld text1, text2;

    // Konstruktor fuer Objekte der Klasse TischKlasse
   
    public Head()
    {
        this.initGui();
    }

    public void initGui() 
    {
        this.setzeGroesse(600,500);
        this.setzeTitel("Head");
        ende = new Knopf("Ende",490,460,100,30);
        ende.setzeKnopfLauscher(this);
        label1 = new BeschriftungsFeld("Wie heißt das Programmm?",10,10,580,30);
        text1 = new TextFeld(10,170,120,30);
        text1.setzeText("Liste Klick");
        text2 = new TextFeld(10,200,120,30);
        text2.setzeText("Liste Doppelklick");
        rollbalken = new Rollbalken(true,10,420,120,30);
        rollbalken.setzeWerte(1,5,3);    //MIN,MAX,Start
        rollbalken.setzeRollbalkenLauscher(this);
        zahlenfeld = new ZahlenFeld(10,380,120,30);
        zahlenfeld.setzeZahl(rollbalken.wert());
        liste = new ListAuswahl(10,230,120,140);
        liste.setzeListAuswahlLauscher(this);
        liste.fuegeAn("Auswahl1");
        liste.fuegeAn("Auswahl2");
        liste.fuegeAn("Auswahl3");
        liste.fuegeAn("Auswahl4");
        knopf2 = new Knopf("macht nix",10,460,120,30);
        knopf2.setzeKnopfLauscher(this);
        knopf1 = new Knopf("start",10,130,120,30);
        knopf1.setzeKnopfLauscher(this);
        stift = new Stift();
    }

    @Override
    public void bearbeiteKnopfDruck(Knopf k)
    {
        if (k ==ende)
        {
            this.gibFrei();
        } 
        else if (k ==knopf2)
        {
            //TODO
        } 
        else if (k ==knopf1)
        {
            //die Struktur des neuronalen Netzes ist beliebig wählbar:
            //Länge des Arrays = Schichten des neuronalen Netzes (inputs = index 0, outputs = letzter index)
            //Werte im Array = Anzahl der Knoten der jeweiligen Schicht
            
            int[] nodes = new int[3];                       
            nodes[0] = 2; nodes[1] = 2; nodes[2] = 1;
            NeuralNetwork nn = new NeuralNetwork(nodes); //nn ist ein neuronales Netz mit 2 inputs, 2 hidden nodes and 1 output 
            
            //nn soll XOR lernen
            
            double[][] inputs = new double[4][2]; //alle 4 möglichen Inputs als 2D-Array: (0,0), (0,1), (1,0), (1,1)
            inputs[0][0] = 0.0; inputs[0][1] = 0.0; 
            inputs[1][0] = 0.0; inputs[1][1] = 1.0; 
            inputs[2][0] = 1.0; inputs[2][1] = 0.0; 
            inputs[3][0] = 1.0; inputs[3][1] = 1.0; 
            
            double[][] targets = new double[4][1]; //die 4 passenden Outputs als 2D-Array: (0,0) => 0, (0,1) => 1, (1,0) => 1, (1,1) => 0
            targets[0][0] = 0.0;
            targets[1][0] = 1.0;
            targets[2][0] = 1.0;
            targets[3][0] = 0.0;
            
            //neuronales Netz 100.000 mal mit "supervised learning" trainieren
            for(int i=0; i<1000; i++)
            {
                for(int j=0; j<100; j++)
                {
                    int r = (int)( Math.random() * 4 );
                    nn.train(inputs[r], targets[r]);
                }
            }
            
            //Ausgabe der trainierten Outputs in der Konsole
            double[] output = nn.feedForward(inputs[0]);
            System.out.println(output[0]);
            output = nn.feedForward(inputs[1]);
            System.out.println(output[0]);
            output = nn.feedForward(inputs[2]);
            System.out.println(output[0]);
            output = nn.feedForward(inputs[3]);
            System.out.println(output[0]);
            
            System.out.println();
        }
    }

    @Override
    public void bearbeiteRollbalkenBewegung(Rollbalken k)
    {
        if (k ==rollbalken)
        {
            zahlenfeld.setzeZahl(rollbalken.wert());
        }
    }

    @Override
    public void bearbeiteAuswahl(ListAuswahl k)
    {
        if (k ==liste)
        {
            text1.setzeText(liste.gewaehlterText());
        }
    }

    @Override
    public void bearbeiteDoppelklick(ListAuswahl k)
    {
        if (k ==liste)
        {
            text2.setzeText(liste.gewaehlterText());
        }
    }
}
