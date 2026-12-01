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
            NeuralNetwork nn = new NeuralNetwork(2,3,2);
            double[] input = new double[2];
            input[0] = 1.0;
            input[1] = 0.0;
            double[] target = new double[2];
            target[0] = 1.0;
            target[1] = 0.0;
            nn.train(input, target);
            double[] output = nn.feedForward(input);
            System.out.println(output[0]);
            System.out.println(output[1]);
            
            // Matrix m1 = new Matrix(2,3);
            // Matrix m2 = new Matrix(3,2);
            // m1.randomize();
            // m2.randomize(); 
            // m1.print();
            // m2.print();
            // m1 = Matrix.multiply(m1, m2);
            // m1.print();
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
