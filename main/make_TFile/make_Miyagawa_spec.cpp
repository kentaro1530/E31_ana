#include "../../inc/root_util.hh"
#include "../../inc/read_file.hh"

TGraph* makeGraph_conv(const std::string &file_name){
  std::vector<std::vector<double> > xy=read_file::read_xy2(file_name);
  std::vector<double> x, y;
  for( double m = 1.4; m < 1.5; m += 0.001 ){
    x.push_back(m);
    y.push_back(reso::conv_kn(m, xy[0], xy[1]));
    //    std::cout<<xy[0][i]<<"   "<<reso::conv_kn(xy[0][i], xy[0], xy[1])<<std::endl;
  }
  TGraph *gra=new TGraph(x.size(), &x[0], &y[0]);
  return root_util::set_opts(gra);
}

void make_Miyagawa_spec(){
  TGraph *gra_pimSp_blue=read_file::makeGraph2("txt/miyagawa_pimSp_blue.txt");
  TGraph *gra_pipSm_blue=read_file::makeGraph2("txt/miyagawa_pipSm_blue.txt");
  TGraph *gra_pi0S0_blue=read_file::makeGraph2("txt/miyagawa_pi0S0_blue.txt");
  TGraph *gra_pimS0_blue=read_file::makeGraph2("txt/miyagawa_pimS0_blue.txt");
  gra_pimSp_blue-> Write("pimSp_miyagawa_blue");
  gra_pipSm_blue-> Write("pipSm_miyagawa_blue");
  gra_pi0S0_blue-> Write("pi0S0_miyagawa_blue");
  gra_pimS0_blue-> Write("pimS0_miyagawa_blue");

  TGraph *gra_pimSp_blue_conv=read_file::makeGraph_conv2("txt/miyagawa_pimSp_blue.txt");
  TGraph *gra_pipSm_blue_conv=read_file::makeGraph_conv2("txt/miyagawa_pipSm_blue.txt");
  TGraph *gra_pimS0_blue_conv=read_file::makeGraph_conv2("txt/miyagawa_pimS0_blue.txt");
  TGraph *gra_pi0S0_blue_conv=read_file::makeGraph_conv2("txt/miyagawa_pi0S0_blue.txt");
  gra_pimSp_blue_conv-> Write("pimSp_miyagawa_blue_conv");
  gra_pipSm_blue_conv-> Write("pipSm_miyagawa_blue_conv");
  gra_pimS0_blue_conv-> Write("pimS0_miyagawa_blue_conv");
  gra_pi0S0_blue_conv-> Write("pi0S0_miyagawa_blue_conv");

  TGraph *gra_pimSp_red=read_file::makeGraph2("txt/miyagawa_pimSp_red.txt");
  TGraph *gra_pipSm_red=read_file::makeGraph2("txt/miyagawa_pipSm_red.txt");
  TGraph *gra_pi0S0_red=read_file::makeGraph2("txt/miyagawa_pi0S0_red.txt");
  TGraph *gra_pimS0_red=read_file::makeGraph2("txt/miyagawa_pimS0_red.txt");
  gra_pimSp_red-> Write("pimSp_miyagawa_red");
  gra_pipSm_red-> Write("pipSm_miyagawa_red");
  gra_pi0S0_red-> Write("pi0S0_miyagawa_red");
  gra_pimS0_red-> Write("pimS0_miyagawa_red");

  TGraph *gra_pimSp_red_conv=read_file::makeGraph_conv2("txt/miyagawa_pimSp_red.txt");
  TGraph *gra_pipSm_red_conv=read_file::makeGraph_conv2("txt/miyagawa_pipSm_red.txt");
  TGraph *gra_pimS0_red_conv=read_file::makeGraph_conv2("txt/miyagawa_pimS0_red.txt");
  TGraph *gra_pi0S0_red_conv=read_file::makeGraph_conv2("txt/miyagawa_pi0S0_red.txt");
  gra_pimSp_red_conv-> Write("pimSp_miyagawa_red_conv");
  gra_pipSm_red_conv-> Write("pipSm_miyagawa_red_conv");
  gra_pimS0_red_conv-> Write("pimS0_miyagawa_red_conv");
  gra_pi0S0_red_conv-> Write("pi0S0_miyagawa_red_conv");

  TGraph *gra_pimSp_green=read_file::makeGraph2("txt/miyagawa_pimSp_green.txt");
  TGraph *gra_pipSm_green=read_file::makeGraph2("txt/miyagawa_pipSm_green.txt");
  TGraph *gra_pi0S0_green=read_file::makeGraph2("txt/miyagawa_pi0S0_green.txt");
  TGraph *gra_pimS0_green=read_file::makeGraph2("txt/miyagawa_pimS0_green.txt");
  gra_pimSp_green-> Write("pimSp_miyagawa_green");
  gra_pipSm_green-> Write("pipSm_miyagawa_green");
  gra_pi0S0_green-> Write("pi0S0_miyagawa_green");
  gra_pimS0_green-> Write("pimS0_miyagawa_green");

  TGraph *gra_pimSp_green_conv=read_file::makeGraph_conv2("txt/miyagawa_pimSp_green.txt");
  TGraph *gra_pipSm_green_conv=read_file::makeGraph_conv2("txt/miyagawa_pipSm_green.txt");
  TGraph *gra_pimS0_green_conv=read_file::makeGraph_conv2("txt/miyagawa_pimS0_green.txt");
  TGraph *gra_pi0S0_green_conv=read_file::makeGraph_conv2("txt/miyagawa_pi0S0_green.txt");
  gra_pimSp_green_conv-> Write("pimSp_miyagawa_green_conv");
  gra_pipSm_green_conv-> Write("pipSm_miyagawa_green_conv");
  gra_pimS0_green_conv-> Write("pimS0_miyagawa_green_conv");
  gra_pi0S0_green_conv-> Write("pi0S0_miyagawa_green_conv");

  {
    TGraph *gra_pimSp = makeGraph_conv("txt/miyagawa_pimSp_green.txt");
    TGraph *gra_pipSm = makeGraph_conv("txt/miyagawa_pipSm_green.txt");

    std::vector<double> xs, ys;
    for( int i=0; i<gra_pimSp->GetN(); i++ ){
      double x, y, x2, y2;
      gra_pimSp->GetPoint(i, x, y);
      gra_pipSm->GetPoint(i, x2, y2);
      xs.push_back(x);
      ys.push_back(y-y2);
    }
    TGraph *gra = root_util::set_opts(new TGraph(xs.size(), &xs[0], &ys[0]));
    gra-> Write("interfer_miyagawa_green_conv");
  }

  {
    TGraph *gra_pimSp = makeGraph_conv("txt/miyagawa_pimSp_red.txt");
    TGraph *gra_pipSm = makeGraph_conv("txt/miyagawa_pipSm_red.txt");

    std::vector<double> xs, ys;
    for( int i=0; i<gra_pimSp->GetN(); i++ ){
      double x, y, x2, y2;
      gra_pimSp->GetPoint(i, x, y);
      gra_pipSm->GetPoint(i, x2, y2);
      xs.push_back(x);
      ys.push_back(y-y2);
    }
    TGraph *gra = root_util::set_opts(new TGraph(xs.size(), &xs[0], &ys[0]));
    gra-> Write("interfer_miyagawa_red_conv");
  }

  {
    TGraph *gra_pimSp = makeGraph_conv("txt/miyagawa_pimSp_blue.txt");
    TGraph *gra_pipSm = makeGraph_conv("txt/miyagawa_pipSm_blue.txt");

    std::vector<double> xs, ys;
    for( int i=0; i<gra_pimSp->GetN(); i++ ){
      double x, y, x2, y2;
      gra_pimSp->GetPoint(i, x, y);
      gra_pipSm->GetPoint(i, x2, y2);
      xs.push_back(x);
      ys.push_back(y-y2);
    }
    TGraph *gra = root_util::set_opts(new TGraph(xs.size(), &xs[0], &ys[0]));
    gra-> Write("interfer_miyagawa_blue_conv");
  }
  
  
 
  // std::cout<<"aaa"<<std::endl;
  // std::cout<<gra_pimSp_green_conv->GetN()<<std::endl;
  // std::cout<<gra_pipSm_green_conv->GetN()<<std::endl;

  // std::cout<<gra_pimSp_red_conv->GetN()<<std::endl;
  // std::cout<<gra_pipSm_red_conv->GetN()<<std::endl;

  // std::cout<<gra_pimSp_blue_conv->GetN()<<std::endl;
  // std::cout<<gra_pipSm_blue_conv->GetN()<<std::endl;
  // std::cout<<"bbb"<<std::endl;
  // exit(0);

}

