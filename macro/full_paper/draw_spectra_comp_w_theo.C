#include "../init.C"
#include "../make_gra.C"

const TString infileroot="~/spectra_fit.root";
const TString infileroot2="~/spectra.root";
TGraphErrors* setStyle(TGraphErrors *gra);

int color[5] = { 3, 5, 6, kRed, kBlue };

void draw_spectra_comp_w_theo(){
  init();
  TFile *f=new TFile(infileroot);
  TFile *f2=new TFile(infileroot2);
  TCanvas *c1 = new TCanvas("c1", "c1");
  
  TGraphErrors *gra_data=setStyle(make_data_I0());
  gra_data-> GetYaxis()-> SetRangeUser(0, 30);
  TGraph *gra[5];
  gra[0] = (TGraph*)f2->Get("pi0S0_miyagawa_blue_conv");
  gra[1] = (TGraph*)f2->Get("pi0S0_miyagawa_red_conv");
  gra[2] = (TGraph*)f2->Get("pi0S0_miyagawa_green_conv");
  gra[3] = (TGraph*)f2->Get("pi0S0_modelA_conv");
  gra[4] = (TGraph*)f2->Get("pi0S0_modelB_conv");
  TLegend *leg=new TLegend(0.2, 0.5, 0.45, 0.95);
  leg-> SetBorderSize(0);
  leg-> SetFillStyle(0);
  leg-> AddEntry(gra_data, "Data", "lpe");
  leg-> AddEntry(gra[0], "Cieply and Smejkal", "lp");
  leg-> AddEntry(gra[1], "Ohnishi", "lp");
  leg-> AddEntry(gra[2], "ORB", "lp");
  leg-> AddEntry(gra[3], "DCC model.A", "lp");
  leg-> AddEntry(gra[4], "DCC model.B", "lp");
  gra_data-> Draw("AP");
  leg-> Draw();
  for( int i=0; i<5; i++ ){
    gra[i]-> SetLineColor(color[i]);
    gra[i]-> SetLineWidth(2);
    gra[i]-> Draw("PL");
  }
  c1-> Print("pic/full_paper/I0_comp_theo.eps");
    
  gra_data=setStyle(make_data_sub());
  gra_data-> GetYaxis()-> SetRangeUser(0, 30);
  gra[0] = (TGraph*)f2->Get("interfer_miyagawa_blue_conv");
  gra[1] = (TGraph*)f2->Get("interfer_miyagawa_red_conv");
  gra[2] = (TGraph*)f2->Get("interfer_miyagawa_green_conv");
  gra[3] = (TGraph*)f2->Get("interfer_A_conv");
  gra[4] = (TGraph*)f2->Get("interfer_B_conv");
  gra_data-> Draw("AP");
  for( int i=0; i<5; i++ ){
    gra[i]-> SetLineColor(color[i]);
    gra[i]-> SetLineWidth(2);
    gra[i]-> Draw("PL");
  }
  c1-> Print("pic/full_paper/interfer_comp_theo.eps");
  
  gra_data=(TGraphErrors*)f-> Get("gra_pimS0_CS");
  gra_data-> GetYaxis()-> SetRangeUser(0, 30);
  gra[0] = (TGraph*)f2->Get("pimS0_miyagawa_blue_conv");
  gra[1] = (TGraph*)f2->Get("pimS0_miyagawa_red_conv");
  gra[2] = (TGraph*)f2->Get("pimS0_miyagawa_green_conv");
  gra[3] = (TGraph*)f2->Get("pimS0_modelA_conv");
  gra[4] = (TGraph*)f2->Get("pimS0_modelB_conv");
  gra_data-> Draw("AP");
  for( int i=0; i<5; i++ ){
    gra[i]-> SetLineColor(color[i]);
    gra[i]-> SetLineWidth(2);
    gra[i]-> Draw("PL");
  }
  c1-> Print("pic/full_paper/I1_comp_theo.eps");
  
  //  gra_sub-> Draw();
  //  gra_pimS0_CS -> Draw();
};

TGraphErrors* setStyle(TGraphErrors* gra){
  gra-> GetXaxis()-> SetRangeUser(1.35, 1.5);

  gra-> GetXaxis()-> CenterTitle();
  gra-> GetXaxis()->SetLabelSize(0.05);
  gra-> GetXaxis()->SetTitleSize(0.06);
  gra-> GetXaxis()-> SetTitle("#pi #Sigma mass [GeV/c^{2}]");

  gra-> GetYaxis()-> CenterTitle();
  gra-> GetYaxis()->SetLabelSize(0.05);
  gra-> GetYaxis()->SetTitleSize(0.06);
  gra-> GetYaxis()-> SetTitle("#frac{d^{2}#sigma}{d#Omega dm} #mub/sr MeV");

  gra-> SetLineWidth(3);
  gra-> SetTitle("");

  return gra;
}
