#include "Analysis/VVAnalysis/interface/ZZGenSelector.h"
#include "TMath.h"
#include <boost/algorithm/string.hpp>

void ZZGenSelector::Init(TTree* tree) {
  //allChannels_ = {"ee","mm",};
  hists1D_ = {"Genyield",
              "GenMass",
              "GenMassFull",
              "GennJets",
              "GennJets_central",
              "GenjetPt[1]",
              "GenjetPt[0]",
              "GenjetEta[0]",
              "GenjetEta[1]",
              "GenabsjetEta[0]",
              "GenabsjetEta[1]",
              "Genmjj",
              "GendEtajj",
              "GenMass0j",
              "GenMass1j",
              "GenMass2j",
              "GenMass3j",
              "GenMass34j",
              "GenMass4j",
              "GenMass0jFull",
              "GenMass1jFull",
              "GenMass2jFull",
              "GenMass3jFull",
              "GenMass34jFull",
              "GenMass4jFull",
              "GenLepPt",
              "GenLepPt1",
              "GenLepPt2",
              "GenLepEta",
              "GenZZPt",
              "GendPhiZ1Z2",
              "GendRZ1Z2",
              "GenZPtLeading",
              "GenZPtSubleading",
              "GenCosTheta1",
              "GenCosTheta2",
              "GenCosThetaStar",
              "GenRapidityDiff",
              "GendPhiOSll",
              "GenCosThetaLeading",
              "GenCosThetaSubleading",
              "GenCosThetaStarLeading"};

  weighthists1D_ = {"Genyield",      "GenMass",       "GenMassFull",     "GennJets",        "GennJets_central", "GenjetPt[1]",   "GenjetPt[0]",
                    "GenjetEta[0]",  "GenjetEta[1]",  "GenabsjetEta[0]", "GenabsjetEta[1]", "Genmjj",           "GendEtajj",     "GenMass0j",
                    "GenMass1j",     "GenMass2j",     "GenMass3j",       "GenMass34j",      "GenMass4j",        "GenMass0jFull", "GenMass1jFull",
                    "GenMass2jFull", "GenMass3jFull", "GenMass34jFull",  "GenMass4jFull"};

  // histMap2D_ = {"GenZ1Mass_GenZ2Mass"};
  SelectorBase::Init(tree);
}

void ZZGenSelector::LoadBranchesUWVV(Long64_t entry, std::pair<Systematic, std::string> variation) {
  Genweight = 1;
  b_genWeight->GetEntry(entry);
  b_Genl1PdgId->GetEntry(entry);
  b_Genl2PdgId->GetEntry(entry);
  b_Genl3PdgId->GetEntry(entry);
  b_Genl1Mass->GetEntry(entry);
  b_Genl2Mass->GetEntry(entry);
  b_Genl3Mass->GetEntry(entry);
  b_Genl1Pt->GetEntry(entry);
  b_Genl2Pt->GetEntry(entry);
  b_Genl3Pt->GetEntry(entry);
  b_Genl1Eta->GetEntry(entry);
  b_Genl2Eta->GetEntry(entry);
  b_Genl3Eta->GetEntry(entry);
  b_Genl1Phi->GetEntry(entry);
  b_Genl2Phi->GetEntry(entry);
  b_Genl3Phi->GetEntry(entry);
  b_GenjetPt->GetEntry(entry);
  b_GenjetEta->GetEntry(entry);
  b_Genmjj->GetEntry(entry);

  if (isMC_ && weight_info_ > 0) {
    b_scaleWeights->GetEntry(entry);
    lheWeights = *scaleWeights;
    if (weight_info_ == 2) {
      b_pdfWeights->GetEntry(entry);
      // Only keep NNPDF weights
      lheWeights.insert(lheWeights.end(), pdfWeights->begin(), pdfWeights->begin() + std::min(static_cast<size_t>(103), pdfWeights->size()));
    } else if (weight_info_ == 3) {
      b_pdfWeights->GetEntry(entry);
      lheWeights.insert(lheWeights.end(), pdfWeights->begin(), pdfWeights->end());
    }
  }

  // std::cout<<"Is the ZZGenSelectorBase fine until here"<<std::endl;
  if (channel_ == eeee || channel_ == eemm || channel_ == mmee || channel_ == mmmm) {
    b_Genl4PdgId->GetEntry(entry);
    b_Genl4Mass->GetEntry(entry);
    b_Genl4Pt->GetEntry(entry);
    b_Genl4Eta->GetEntry(entry);
    b_Genl4Phi->GetEntry(entry);
    b_GenZ2Mass->GetEntry(entry);
    b_GenZ2Pt->GetEntry(entry);
    b_GenZ2Phi->GetEntry(entry);
    b_GenZ2Eta->GetEntry(entry);
  }
  b_GenZ1Mass->GetEntry(entry);
  b_GenZ1Pt->GetEntry(entry);
  b_GenZ1Phi->GetEntry(entry);
  b_GenZ1Eta->GetEntry(entry);
  // std::cout<<"Genweight before: "<<Genweight<<std::endl;
  Genweight = genWeight;
  if (channel_ == mmee) {
    if (e1e2IsZ1())
      Genweight = 0.0;
    // Makes Genweight 0 if Z1 is ee hence should not go in _mmee histos
  } else if (channel_ == eemm) {
    if (!(e1e2IsZ1()))
      Genweight = 0.0;
    // Makes Genweight 0 if Z1 is mm hence should not go in _eemm
  }
  b_GenMass->GetEntry(entry);
  b_GenPt->GetEntry(entry);
  b_GenEta->GetEntry(entry);
  // std::cout<<"channel in LoadBranches function: "<<channel_<<std::endl;
  if (channel_ == eemm || channel_ == mmee) {
    SetVariables(entry);
  }

  GendPhiZZ = deltaPhi(GenZ1Phi, GenZ2Phi);
  GendRZZ = deltaR(GenZ1Eta, GenZ1Phi, GenZ2Eta, GenZ2Phi);

  GetPolarizationVariables();
  GetPtOrderedPolarizationVariables();
}

float ZZGenSelector::deltaPhi(float phi1, float phi2) {
  float pi = TMath::Pi();
  float dphi = fabs(phi1 - phi2);
  if (dphi > pi)
    dphi = 2.0 * pi - dphi;
  return dphi;
}

float ZZGenSelector::deltaEta(float eta1, float eta2) { return std::abs(eta1 - eta2); }

float ZZGenSelector::deltaR(float eta1, float phi1, float eta2, float phi2) {
  float dPhi = deltaPhi(phi1, phi2);
  float dEta = deltaEta(eta1, eta2);
  return std::sqrt(dPhi * dPhi + dEta * dEta);
}

float ZZGenSelector::PolCosTheta(const TLorentzVector& zzp4, const TLorentzVector& zp4_input, const TLorentzVector& lp4_input) const {
  TLorentzVector zp4 = zp4_input;
  TLorentzVector lp4 = lp4_input;

  lp4.Boost(-zp4.BoostVector());
  zp4.Boost(-zzp4.BoostVector());

  return lp4.Vect().Dot(zp4.Vect()) / (lp4.Vect().Mag() * zp4.Vect().Mag());
}

float ZZGenSelector::PolCosThetaStar(const TLorentzVector& zzp4, const TLorentzVector& zp4_input) const {
  TLorentzVector zp4 = zp4_input;

  zp4.Boost(-zzp4.BoostVector());

  return zp4.Vect().Dot(zzp4.Vect()) / (zp4.Vect().Mag() * zzp4.Vect().Mag());
}

void ZZGenSelector::GetPolarizationVariables() {
  // Define positive leptons from each Z (e.g. lp1p4 is fourvec for positive lep in Z1)
  TLorentzVector lp1p4, lp2p4;
  if (Genl1PdgId > 0)
    lp1p4.SetPtEtaPhiM(Genl1Pt, Genl1Eta, Genl1Phi, Genl1Mass);
  else
    lp1p4.SetPtEtaPhiM(Genl2Pt, Genl2Eta, Genl2Phi, Genl2Mass);
  if (Genl3PdgId > 0)
    lp2p4.SetPtEtaPhiM(Genl3Pt, Genl3Eta, Genl3Phi, Genl3Mass);
  else
    lp2p4.SetPtEtaPhiM(Genl4Pt, Genl4Eta, Genl4Phi, Genl4Mass);
  // Define fourvecs for Z and ZZ candidates
  TLorentzVector z1p4, z2p4, zzp4;
  z1p4.SetPtEtaPhiM(GenZ1Pt, GenZ1Eta, GenZ1Phi, GenZ1Mass);
  z2p4.SetPtEtaPhiM(GenZ2Pt, GenZ2Eta, GenZ2Phi, GenZ2Mass);
  zzp4 = z1p4 + z2p4;

  GenCosTheta1 = PolCosTheta(zzp4, z1p4, lp1p4);
  GenCosTheta2 = PolCosTheta(zzp4, z2p4, lp2p4);
  GenCosThetaStar = PolCosThetaStar(zzp4, z1p4);

  GenRapidityDiff = std::abs(z1p4.Rapidity() - z2p4.Rapidity());

  // delta phi between positron and muon
  if (channel_ == eemm) {
    if (Genl1PdgId > 0) {  //l1 is positron
      if (Genl3PdgId < 0)
        GendPhiOSll = deltaPhi(Genl1Phi, Genl3Phi);
      else
        GendPhiOSll = deltaPhi(Genl1Phi, Genl4Phi);
    } else {  //l2 is positron
      if (Genl3PdgId < 0)
        GendPhiOSll = deltaPhi(Genl2Phi, Genl3Phi);
      else
        GendPhiOSll = deltaPhi(Genl2Phi, Genl4Phi);
    }
  } else if (channel_ == mmee) {
    if (Genl3PdgId > 0) {  //l3 is positron
      if (Genl1PdgId < 0)
        GendPhiOSll = deltaPhi(Genl3Phi, Genl1Phi);
      else
        GendPhiOSll = deltaPhi(Genl3Phi, Genl2Phi);
    } else {  //l4 is positron
      if (Genl1PdgId < 0)
        GendPhiOSll = deltaPhi(Genl4Phi, Genl1Phi);
      else
        GendPhiOSll = deltaPhi(Genl4Phi, Genl2Phi);
    }
  } else {
    GendPhiOSll = -99;
  }
}

void ZZGenSelector::GetPtOrderedPolarizationVariables() {
  // Define positive leptons from each Z (e.g. lp1p4 is fourvec for positive lep in Z1)
  TLorentzVector lp1p4, lp2p4;
  TLorentzVector z1p4, z2p4, zzp4;
  if (GenZ1Pt > GenZ2Pt) {
    if (Genl1PdgId > 0)
      lp1p4.SetPtEtaPhiM(Genl1Pt, Genl1Eta, Genl1Phi, Genl1Mass);
    else
      lp1p4.SetPtEtaPhiM(Genl2Pt, Genl2Eta, Genl2Phi, Genl2Mass);
    if (Genl3PdgId > 0)
      lp2p4.SetPtEtaPhiM(Genl3Pt, Genl3Eta, Genl3Phi, Genl3Mass);
    else
      lp2p4.SetPtEtaPhiM(Genl4Pt, Genl4Eta, Genl4Phi, Genl4Mass);
    z1p4.SetPtEtaPhiM(GenZ1Pt, GenZ1Eta, GenZ1Phi, GenZ1Mass);
    z2p4.SetPtEtaPhiM(GenZ2Pt, GenZ2Eta, GenZ2Phi, GenZ2Mass);
  } else {
    if (Genl3PdgId > 0)
      lp1p4.SetPtEtaPhiM(Genl3Pt, Genl3Eta, Genl3Phi, Genl3Mass);
    else
      lp1p4.SetPtEtaPhiM(Genl4Pt, Genl4Eta, Genl4Phi, Genl4Mass);
    if (Genl1PdgId > 0)
      lp2p4.SetPtEtaPhiM(Genl1Pt, Genl1Eta, Genl1Phi, Genl1Mass);
    else
      lp2p4.SetPtEtaPhiM(Genl2Pt, Genl2Eta, Genl2Phi, Genl2Mass);
    z1p4.SetPtEtaPhiM(GenZ2Pt, GenZ2Eta, GenZ2Phi, GenZ2Mass);
    z2p4.SetPtEtaPhiM(GenZ1Pt, GenZ1Eta, GenZ1Phi, GenZ1Mass);
  }
  zzp4 = z1p4 + z2p4;

  GenCosThetaLeading = PolCosTheta(zzp4, z1p4, lp1p4);
  GenCosThetaSubleading = PolCosTheta(zzp4, z2p4, lp2p4);
  GenCosThetaStarLeading = PolCosThetaStar(zzp4, z1p4);
}

void ZZGenSelector::LoadBranchesNanoAOD(Long64_t entry, std::pair<Systematic, std::string> variation) {
  throw std::domain_error("NanoAOD ntuples not supported for ZZGenSelector!");
}

void ZZGenSelector::SetBranchesNanoAOD() { throw std::domain_error("NanoAOD ntuples not supported for ZZGenSelector!"); }

unsigned int ZZGenSelector::GetLheWeightInfo() {
  std::vector<std::string> noLheWeights = {"ggZZ2e2mu",
                                           "ggZZ4e",
                                           "ggZZ4m",
                                           "ggZZ4t",
                                           "ggZZ2e2tau",
                                           "ggZZ2mu2tau",
                                           "zz4l-sherpa",
                                           "ZZJJTo2e2mu-EWK-phantom",
                                           "ZZJJTo4e-EWK-phantom",
                                           "ZZJJTo4mu-EWK-phantom"};
  std::vector<std::string> scaleAndPdfWeights = {"wz3lnu-powheg", "wz3lnu-mg5amcnlo", "ZZZ", "WZZ", "WWZ", "zz4l-powheg", "zz4l-amcatnlo", "ZZJJTo4L-EWK"};
  std::vector<std::string> allLheWeights = {
      //"wzjj-aqgcft", "wzjj-aqgcfm", "wzjj-aqgcfs",
      //"wz-atgc_pt0-200", "wz-atgc_pt200-300",
      //"wz-atgc_pt300"
  };

  if ((std::find(noLheWeights.begin(), noLheWeights.end(), name_) != noLheWeights.end()))
    return 0;
  if (std::find(scaleAndPdfWeights.begin(), scaleAndPdfWeights.end(), name_) != scaleAndPdfWeights.end())
    return 2;
  if (std::find(allLheWeights.begin(), allLheWeights.end(), name_) != allLheWeights.end())
    return 3;
  return 1;
}

void ZZGenSelector::SetBranchesUWVV() {
  if (isMC_) {
    fChain->SetBranchAddress("genWeight", &genWeight, &b_genWeight);

    weight_info_ = GetLheWeightInfo();
    if (weight_info_ > 0) {
      fChain->SetBranchAddress("scaleWeights", &scaleWeights, &b_scaleWeights);
    }
    if ((weight_info_ == 2 || weight_info_ == 3)) {
      fChain->SetBranchAddress("pdfWeights", &pdfWeights, &b_pdfWeights);
    }
  }

  if (channel_ == eeee) {
    // std::cout<<"enum channel_: "<<channel_<<std::endl;
    fChain->SetBranchAddress("e1_e2_Mass", &GenZ1Mass, &b_GenZ1Mass);
    fChain->SetBranchAddress("e3_e4_Mass", &GenZ2Mass, &b_GenZ2Mass);
    fChain->SetBranchAddress("e1_e2_Pt", &GenZ1Pt, &b_GenZ1Pt);
    fChain->SetBranchAddress("e3_e4_Pt", &GenZ2Pt, &b_GenZ2Pt);
    fChain->SetBranchAddress("e1_e2_Phi", &GenZ1Phi, &b_GenZ1Phi);
    fChain->SetBranchAddress("e3_e4_Phi", &GenZ2Phi, &b_GenZ2Phi);
    fChain->SetBranchAddress("e1_e2_Eta", &GenZ1Eta, &b_GenZ1Eta);
    fChain->SetBranchAddress("e3_e4_Eta", &GenZ2Eta, &b_GenZ2Eta);
    fChain->SetBranchAddress("e1PdgId", &Genl1PdgId, &b_Genl1PdgId);
    fChain->SetBranchAddress("e2PdgId", &Genl2PdgId, &b_Genl2PdgId);
    fChain->SetBranchAddress("e3PdgId", &Genl3PdgId, &b_Genl3PdgId);
    fChain->SetBranchAddress("e4PdgId", &Genl4PdgId, &b_Genl4PdgId);
    fChain->SetBranchAddress("e1Mass", &Genl1Mass, &b_Genl1Mass);
    fChain->SetBranchAddress("e2Mass", &Genl2Mass, &b_Genl2Mass);
    fChain->SetBranchAddress("e3Mass", &Genl3Mass, &b_Genl3Mass);
    fChain->SetBranchAddress("e4Mass", &Genl4Mass, &b_Genl4Mass);
    fChain->SetBranchAddress("e1Pt", &Genl1Pt, &b_Genl1Pt);
    fChain->SetBranchAddress("e2Pt", &Genl2Pt, &b_Genl2Pt);
    fChain->SetBranchAddress("e3Pt", &Genl3Pt, &b_Genl3Pt);
    fChain->SetBranchAddress("e4Pt", &Genl4Pt, &b_Genl4Pt);
    fChain->SetBranchAddress("e1Eta", &Genl1Eta, &b_Genl1Eta);
    fChain->SetBranchAddress("e2Eta", &Genl2Eta, &b_Genl2Eta);
    fChain->SetBranchAddress("e3Eta", &Genl3Eta, &b_Genl3Eta);
    fChain->SetBranchAddress("e4Eta", &Genl4Eta, &b_Genl4Eta);
    fChain->SetBranchAddress("e1Phi", &Genl1Phi, &b_Genl1Phi);
    fChain->SetBranchAddress("e2Phi", &Genl2Phi, &b_Genl2Phi);
    fChain->SetBranchAddress("e3Phi", &Genl3Phi, &b_Genl3Phi);
    fChain->SetBranchAddress("e4Phi", &Genl4Phi, &b_Genl4Phi);
  }
  // Add 2e2mu channel also but it still needs to differentiate which one is Z1Mass and which one is Z2Mass leptons
  // This is done with a flag at the time of Process for each event on the fly
  else if (channel_ == eemm || channel_ == mmee) {
    fChain->SetBranchAddress("e1_e2_Mass", &GenZ1Mass, &b_GenZ1Mass);
    fChain->SetBranchAddress("m1_m2_Mass", &GenZ2Mass, &b_GenZ2Mass);
    fChain->SetBranchAddress("e1_e2_Pt", &GenZ1Pt, &b_GenZ1Pt);
    fChain->SetBranchAddress("m1_m2_Pt", &GenZ2Pt, &b_GenZ2Pt);
    fChain->SetBranchAddress("e1_e2_Phi", &GenZ1Phi, &b_GenZ1Phi);
    fChain->SetBranchAddress("m1_m2_Phi", &GenZ2Phi, &b_GenZ2Phi);
    fChain->SetBranchAddress("e1_e2_Eta", &GenZ1Eta, &b_GenZ1Eta);
    fChain->SetBranchAddress("m1_m2_Eta", &GenZ2Eta, &b_GenZ2Eta);
    fChain->SetBranchAddress("e1PdgId", &Genl1PdgId, &b_Genl1PdgId);
    fChain->SetBranchAddress("e2PdgId", &Genl2PdgId, &b_Genl2PdgId);
    fChain->SetBranchAddress("m1PdgId", &Genl3PdgId, &b_Genl3PdgId);
    fChain->SetBranchAddress("m2PdgId", &Genl4PdgId, &b_Genl4PdgId);
    fChain->SetBranchAddress("e1Mass", &Genl1Mass, &b_Genl1Mass);
    fChain->SetBranchAddress("e2Mass", &Genl2Mass, &b_Genl2Mass);
    fChain->SetBranchAddress("m1Mass", &Genl3Mass, &b_Genl3Mass);
    fChain->SetBranchAddress("m2Mass", &Genl4Mass, &b_Genl4Mass);
    fChain->SetBranchAddress("e1Pt", &Genl1Pt, &b_Genl1Pt);
    fChain->SetBranchAddress("e2Pt", &Genl2Pt, &b_Genl2Pt);
    fChain->SetBranchAddress("m1Pt", &Genl3Pt, &b_Genl3Pt);
    fChain->SetBranchAddress("m2Pt", &Genl4Pt, &b_Genl4Pt);
    fChain->SetBranchAddress("e1Eta", &Genl1Eta, &b_Genl1Eta);
    fChain->SetBranchAddress("e2Eta", &Genl2Eta, &b_Genl2Eta);
    fChain->SetBranchAddress("m1Eta", &Genl3Eta, &b_Genl3Eta);
    fChain->SetBranchAddress("m2Eta", &Genl4Eta, &b_Genl4Eta);
    fChain->SetBranchAddress("e1Phi", &Genl1Phi, &b_Genl1Phi);
    fChain->SetBranchAddress("e2Phi", &Genl2Phi, &b_Genl2Phi);
    fChain->SetBranchAddress("m1Phi", &Genl3Phi, &b_Genl3Phi);
    fChain->SetBranchAddress("m2Phi", &Genl4Phi, &b_Genl4Phi);
  } else if (channel_ == mmmm) {
    fChain->SetBranchAddress("m1_m2_Mass", &GenZ1Mass, &b_GenZ1Mass);
    fChain->SetBranchAddress("m3_m4_Mass", &GenZ2Mass, &b_GenZ2Mass);
    fChain->SetBranchAddress("m1_m2_Pt", &GenZ1Pt, &b_GenZ1Pt);
    fChain->SetBranchAddress("m3_m4_Pt", &GenZ2Pt, &b_GenZ2Pt);
    fChain->SetBranchAddress("m1_m2_Phi", &GenZ1Phi, &b_GenZ1Phi);
    fChain->SetBranchAddress("m3_m4_Phi", &GenZ2Phi, &b_GenZ2Phi);
    fChain->SetBranchAddress("m1_m2_Eta", &GenZ1Eta, &b_GenZ1Eta);
    fChain->SetBranchAddress("m3_m4_Eta", &GenZ2Eta, &b_GenZ2Eta);
    fChain->SetBranchAddress("m1PdgId", &Genl1PdgId, &b_Genl1PdgId);
    fChain->SetBranchAddress("m2PdgId", &Genl2PdgId, &b_Genl2PdgId);
    fChain->SetBranchAddress("m3PdgId", &Genl3PdgId, &b_Genl3PdgId);
    fChain->SetBranchAddress("m4PdgId", &Genl4PdgId, &b_Genl4PdgId);
    fChain->SetBranchAddress("m1Mass", &Genl1Mass, &b_Genl1Mass);
    fChain->SetBranchAddress("m2Mass", &Genl2Mass, &b_Genl2Mass);
    fChain->SetBranchAddress("m3Mass", &Genl3Mass, &b_Genl3Mass);
    fChain->SetBranchAddress("m4Mass", &Genl4Mass, &b_Genl4Mass);
    fChain->SetBranchAddress("m1Pt", &Genl1Pt, &b_Genl1Pt);
    fChain->SetBranchAddress("m2Pt", &Genl2Pt, &b_Genl2Pt);
    fChain->SetBranchAddress("m3Pt", &Genl3Pt, &b_Genl3Pt);
    fChain->SetBranchAddress("m4Pt", &Genl4Pt, &b_Genl4Pt);
    fChain->SetBranchAddress("m1Eta", &Genl1Eta, &b_Genl1Eta);
    fChain->SetBranchAddress("m2Eta", &Genl2Eta, &b_Genl2Eta);
    fChain->SetBranchAddress("m3Eta", &Genl3Eta, &b_Genl3Eta);
    fChain->SetBranchAddress("m4Eta", &Genl4Eta, &b_Genl4Eta);
    fChain->SetBranchAddress("m1Phi", &Genl1Phi, &b_Genl1Phi);
    fChain->SetBranchAddress("m2Phi", &Genl2Phi, &b_Genl2Phi);
    fChain->SetBranchAddress("m3Phi", &Genl3Phi, &b_Genl3Phi);
    fChain->SetBranchAddress("m4Phi", &Genl4Phi, &b_Genl4Phi);
  } else
    throw std::invalid_argument("Invalid channel choice!");

  fChain->SetBranchAddress("Mass", &GenMass, &b_GenMass);
  fChain->SetBranchAddress("Pt", &GenPt, &b_GenPt);
  fChain->SetBranchAddress("Eta", &GenEta, &b_GenEta);
  fChain->SetBranchAddress("jetPt", &GenjetPt, &b_GenjetPt);
  fChain->SetBranchAddress("jetEta", &GenjetEta, &b_GenjetEta);
  fChain->SetBranchAddress("mjj", &Genmjj, &b_Genmjj);
}

void ZZGenSelector::SetVariables(Long64_t entry) {
  if (!(e1e2IsZ1())) {
    std::swap(GenZ1Mass, GenZ2Mass);
    std::swap(GenZ1Pt, GenZ2Pt);
    std::swap(GenZ1Phi, GenZ2Phi);
    std::swap(GenZ1Eta, GenZ2Eta);
    std::swap(Genl1PdgId, Genl3PdgId);
    std::swap(Genl2PdgId, Genl4PdgId);
    std::swap(Genl1Mass, Genl3Mass);
    std::swap(Genl2Mass, Genl4Mass);
    std::swap(Genl1Pt, Genl3Pt);
    std::swap(Genl2Pt, Genl4Pt);
    std::swap(Genl1Eta, Genl3Eta);
    std::swap(Genl2Eta, Genl4Eta);
    std::swap(Genl1Phi, Genl3Phi);
    std::swap(Genl2Phi, Genl4Phi);
  }
}
bool ZZGenSelector::ZZSelection() { return (GenZ1Mass > 60.0 && GenZ1Mass < 120.0) && (GenZ2Mass > 60.0 && GenZ2Mass < 120.0); }
// We already require 4 < Z1,Z2 < 120  in the "Loose Skim"
bool ZZGenSelector::ZSelection() { return GenZ1Mass > 40.0 && GenZ2Mass > 12.0; }
bool ZZGenSelector::Z4lSelection() { return GenMass > 80.0 && GenMass < 100.0; }

bool ZZGenSelector::e1e2IsZ1() { return (std::abs(GenZ1Mass - 91.1876) < std::abs(GenZ2Mass - 91.1876)); }

void ZZGenSelector::FillHistograms(Long64_t entry, std::pair<Systematic, std::string> variation) {
  for (size_t i = 0; i < lheWeights.size(); i++)  // expect 0 to 111 currently
  {
    SafeHistFill(weighthistMap1D_, getHistName("GenMassFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);

    if (GenjetPt->size() == 0 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass0jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else if (GenjetPt->size() == 1 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass1jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else if (GenjetPt->size() == 2 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass2jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else {
      if (GenjetPt->size() == 3 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass3jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }

      if (GenjetPt->size() >= 3 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass34jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }

      if (GenjetPt->size() >= 4 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass4jFull", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }
    }
  }

  SafeHistFill(histMap1D_, getHistName("GenMassFull", variation.second), GenMass, Genweight);
  if (GenjetPt->size() == 0 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass0jFull", variation.second), GenMass, Genweight);
  } else if (GenjetPt->size() == 1 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass1jFull", variation.second), GenMass, Genweight);
  } else if (GenjetPt->size() == 2 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass2jFull", variation.second), GenMass, Genweight);
  } else {
    if (GenjetPt->size() == 3 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass3jFull", variation.second), GenMass, Genweight);
    }

    if (GenjetPt->size() >= 3 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass34jFull", variation.second), GenMass, Genweight);
    }

    if (GenjetPt->size() >= 4 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass4jFull", variation.second), GenMass, Genweight);
    }
  }

  // Above doesn't have 60,120 GeV cut, below has.

  if (!ZZSelection())
    return;

  for (size_t i = 0; i < lheWeights.size(); i++)  // expect 0 to 111 currently
  {
    SafeHistFill(weighthistMap1D_, getHistName("Genyield", variation.second), 1, i, lheWeights[i] / lheWeights[0] * Genweight);
    SafeHistFill(weighthistMap1D_, getHistName("GenMass", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenZZPt", variation.second), GenPt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenZPt", variation.second), GenZ1Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenZPt", variation.second), GenZ2Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenLepPt", variation.second), Genl1Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenLepPt", variation.second), Genl2Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenLepPt", variation.second), Genl3Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GenLepPt", variation.second), Genl4Pt, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GendPhiZ1Z2", variation.second), GendPhiZZ, i, lheWeights[i] / lheWeights[0] * Genweight);
    //    SafeHistFill(weighthistMap1D_, getHistName("GendRZ1Z2", variation.second), GendRZZ, i, lheWeights[i] / lheWeights[0] * Genweight);

    SafeHistFill(weighthistMap1D_, getHistName("GennJets", variation.second), GenjetPt->size(), i, lheWeights[i] / lheWeights[0] * Genweight);

    if (GenjetPt->size() > 0 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenjetPt[0]", variation.second), GenjetPt->at(0), i, lheWeights[i] / lheWeights[0] * Genweight);

      SafeHistFill(weighthistMap1D_, getHistName("GenjetEta[0]", variation.second), GenjetEta->at(0), i, lheWeights[i] / lheWeights[0] * Genweight);
      SafeHistFill(
          weighthistMap1D_, getHistName("GenabsjetEta[0]", variation.second), std::abs(GenjetEta->at(0)), i, lheWeights[i] / lheWeights[0] * Genweight);
    }
    if (GenjetPt->size() > 1 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenjetPt[1]", variation.second), GenjetPt->at(1), i, lheWeights[i] / lheWeights[0] * Genweight);

      SafeHistFill(weighthistMap1D_, getHistName("GenjetEta[1]", variation.second), GenjetEta->at(1), i, lheWeights[i] / lheWeights[0] * Genweight);
      SafeHistFill(
          weighthistMap1D_, getHistName("GenabsjetEta[1]", variation.second), std::abs(GenjetEta->at(1)), i, lheWeights[i] / lheWeights[0] * Genweight);

      SafeHistFill(weighthistMap1D_,
                   getHistName("GendEtajj", variation.second),
                   std::abs(GenjetEta->at(1) - GenjetEta->at(0)),
                   i,
                   lheWeights[i] / lheWeights[0] * Genweight);
      SafeHistFill(weighthistMap1D_, getHistName("Genmjj", variation.second), Genmjj, i, lheWeights[i] / lheWeights[0] * Genweight);
    }

    if (GenjetPt->size() == 0 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass0j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else if (GenjetPt->size() == 1 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass1j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else if (GenjetPt->size() == 2 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(weighthistMap1D_, getHistName("GenMass2j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
    } else {
      if (GenjetPt->size() == 3 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass3j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }

      if (GenjetPt->size() >= 3 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass34j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }

      if (GenjetPt->size() >= 4 && GenjetPt->size() == GenjetEta->size()) {
        SafeHistFill(weighthistMap1D_, getHistName("GenMass4j", variation.second), GenMass, i, lheWeights[i] / lheWeights[0] * Genweight);
      }
    }
  }

  //Begin filling ntuple
  if (writeNtp_) {
    SafeSetBranch(ftntp_, getBranchName("Genweight", variation.second), &Genweight);
    SafeSetBranch(ftntp_, getBranchName("GenMass", variation.second), &GenMass);
    ftntp_->Fill();
  }
  //End filling ntuple

  float zpt_array[] = {GenZ1Pt, GenZ2Pt};
  std::sort(zpt_array, zpt_array + 2, std::greater<float>());
  SafeHistFill(histMap1D_, getHistName("Genyield", variation.second), 1, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenMass", variation.second), GenMass, Genweight);
  SafeHistFill(histMap1D_, getHistName("GennJets", variation.second), GenjetPt->size(), Genweight);
  //  SafeHistFill(histMap1D_, getHistName("GenZMass", variation.second), GenZ1Mass, Genweight);
  //  SafeHistFill(histMap1D_, getHistName("GenZMass", variation.second), GenZ2Mass, Genweight);
  //  SafeHistFill(histMap1D_, getHistName("GenZPt", variation.second), GenZ1Pt, Genweight);
  //  SafeHistFill(histMap1D_, getHistName("GenZPt", variation.second), GenZ2Pt, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenZPtLeading", variation.second), zpt_array[0], Genweight);
  SafeHistFill(histMap1D_, getHistName("GenZPtSubleading", variation.second), zpt_array[1], Genweight);
  SafeHistFill(histMap1D_, getHistName("GenZZPt", variation.second), GenPt, Genweight);
  //  SafeHistFill(histMap1D_, getHistName("GenZZEta", variation.second), GenEta, Genweight);
  SafeHistFill(histMap1D_, getHistName("GendPhiZ1Z2", variation.second), GendPhiZZ, Genweight);
  SafeHistFill(histMap1D_, getHistName("GendRZ1Z2", variation.second), GendRZZ, Genweight);

  // Polarization Variables
  SafeHistFill(histMap1D_, getHistName("GenCosTheta1", variation.second), GenCosTheta1, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosTheta2", variation.second), GenCosTheta2, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosThetaCombined", variation.second), GenCosTheta1, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosThetaCombined", variation.second), GenCosTheta2, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosThetaStar", variation.second), GenCosThetaStar, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenRapidityDiff", variation.second), GenRapidityDiff, Genweight);
  if (channel_ == eemm || channel_ == mmee) {
    SafeHistFill(histMap1D_, getHistName("GendPhiOSll", variation.second), GendPhiOSll, Genweight);
  }
  SafeHistFill(histMap1D_, getHistName("GenCosThetaLeading", variation.second), GenCosThetaLeading, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosThetaSubleading", variation.second), GenCosThetaSubleading, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenCosThetaStarLeading", variation.second), GenCosThetaStarLeading, Genweight);

  // Making LeptonPt and Eta plots
  Float_t leps[] = {Genl1Pt, Genl2Pt, Genl3Pt, Genl4Pt};
  std::sort(leps, leps + 4, std::greater<float>());
  SafeHistFill(histMap1D_, getHistName("GenLepPt1", variation.second), leps[0], Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepPt2", variation.second), leps[1], Genweight);

  SafeHistFill(histMap1D_, getHistName("GenLepPt", variation.second), Genl1Pt, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepPt", variation.second), Genl2Pt, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepPt", variation.second), Genl3Pt, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepPt", variation.second), Genl4Pt, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepEta", variation.second), Genl1Eta, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepEta", variation.second), Genl2Eta, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepEta", variation.second), Genl3Eta, Genweight);
  SafeHistFill(histMap1D_, getHistName("GenLepEta", variation.second), Genl4Eta, Genweight);

  // if (Genmjj<=100 || GenMass<=180 ||GenjetPt->size()<2){return;}
  // std::cout<<"bug in selection?"<<std::endl;
  if (GenjetPt->size() > 0 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenjetPt[0]", variation.second), GenjetPt->at(0), Genweight);
    SafeHistFill(histMap1D_, getHistName("GenjetEta[0]", variation.second), GenjetEta->at(0), Genweight);
    SafeHistFill(histMap1D_, getHistName("GenabsjetEta[0]", variation.second), std::abs(GenjetEta->at(0)), Genweight);
  }
  if (GenjetPt->size() > 1 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenjetPt[1]", variation.second), GenjetPt->at(1), Genweight);
    SafeHistFill(histMap1D_, getHistName("GenjetEta[1]", variation.second), GenjetEta->at(1), Genweight);
    SafeHistFill(histMap1D_, getHistName("GenabsjetEta[1]", variation.second), std::abs(GenjetEta->at(1)), Genweight);
    SafeHistFill(histMap1D_, getHistName("Genmjj", variation.second), Genmjj, Genweight);
    SafeHistFill(histMap1D_, getHistName("GendEtajj", variation.second), std::abs(GenjetEta->at(1) - GenjetEta->at(0)), Genweight);
  }

  if (GenjetPt->size() == 0 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass0j", variation.second), GenMass, Genweight);
  } else if (GenjetPt->size() == 1 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass1j", variation.second), GenMass, Genweight);
  } else if (GenjetPt->size() == 2 && GenjetPt->size() == GenjetEta->size()) {
    SafeHistFill(histMap1D_, getHistName("GenMass2j", variation.second), GenMass, Genweight);
  } else {
    if (GenjetPt->size() == 3 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass3j", variation.second), GenMass, Genweight);
    }

    if (GenjetPt->size() >= 3 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass34j", variation.second), GenMass, Genweight);
    }

    if (GenjetPt->size() >= 4 && GenjetPt->size() == GenjetEta->size()) {
      SafeHistFill(histMap1D_, getHistName("GenMass4j", variation.second), GenMass, Genweight);
    }
  }
  // std::cout<<"no bug here?"<<std::endl;
}

void ZZGenSelector::SetupNewDirectory() {
  SelectorBase::SetupNewDirectory();

  InitializeHistogramsFromConfig();
}
