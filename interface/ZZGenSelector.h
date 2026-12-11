#ifndef ZZGenSelector_h
#define ZZGenSelector_h

#include <vector>
#include "Analysis/VVAnalysis/interface/SelectorBase.h"
#include <TH3.h>
#include "TLorentzVector.h"

class ZZGenSelector : public SelectorBase {
public:
  float GendPhiZZ;  //DeltaPhi between Z1 and Z2
  float GendRZZ;    //DeltaR between Z1 and Z2
  std::vector<float>* scaleWeights = NULL;
  std::vector<float>* pdfWeights = NULL;
  std::vector<float> lheWeights;
  unsigned int weight_info_;
  Float_t GenMass;
  Float_t GenPt;
  Float_t GenEta;
  Float_t Genweight;
  Float_t genWeight;
  Float_t GenZ1mass;
  Float_t GenZ2mass;
  Float_t GenZ1pt;
  Float_t GenZ2pt;
  Float_t GenZ1Phi;
  Float_t GenZ2Phi;
  Float_t GenZ1Eta;
  Float_t GenZ2Eta;

  Float_t Genl1PdgId;
  Float_t Genl2PdgId;
  Float_t Genl3PdgId;
  Float_t Genl4PdgId;
  Float_t Genl1Mass;
  Float_t Genl2Mass;
  Float_t Genl3Mass;
  Float_t Genl4Mass;
  Float_t Genl1Pt;
  Float_t Genl2Pt;
  Float_t Genl3Pt;
  Float_t Genl4Pt;
  Float_t Genl1Eta;
  Float_t Genl2Eta;
  Float_t Genl3Eta;
  Float_t Genl4Eta;
  Float_t Genl1Phi;
  Float_t Genl2Phi;
  Float_t Genl3Phi;
  Float_t Genl4Phi;
  std::vector<float>* GenjetPt = NULL;
  std::vector<float>* GenjetEta = NULL;
  Float_t Genmjj;

  TBranch* b_Genmjj;
  TBranch* b_GenjetPt;
  TBranch* b_GenjetEta;
  TBranch* b_genWeight;
  TBranch* b_GenZ1mass;
  TBranch* b_GenZ2mass;
  TBranch* b_GenZ1pt;
  TBranch* b_GenZ2pt;
  TBranch* b_GenZ1Eta;
  TBranch* b_GenZ2Eta;
  TBranch* b_GenZ1Phi;
  TBranch* b_GenZ2Phi;
  TBranch* b_GenMass;
  TBranch* b_GenPt;
  TBranch* b_GenEta;

  TBranch* b_Genl1PdgId;
  TBranch* b_Genl2PdgId;
  TBranch* b_Genl3PdgId;
  TBranch* b_Genl4PdgId;
  TBranch* b_Genl1Mass;
  TBranch* b_Genl2Mass;
  TBranch* b_Genl3Mass;
  TBranch* b_Genl4Mass;
  TBranch* b_Genl1Pt;
  TBranch* b_Genl2Pt;
  TBranch* b_Genl3Pt;
  TBranch* b_Genl4Pt;
  TBranch* b_Genl1Eta;
  TBranch* b_Genl2Eta;
  TBranch* b_Genl3Eta;
  TBranch* b_Genl4Eta;
  TBranch* b_Genl1Phi;
  TBranch* b_Genl2Phi;
  TBranch* b_Genl3Phi;
  TBranch* b_Genl4Phi;

  TBranch* b_pdfWeights;
  TBranch* b_scaleWeights;

  Float_t GenCosTheta1, GenCosTheta2, GenCosThetaStar;
  Float_t GenCosThetaLeading, GenCosThetaSubleading, GenCosThetaStarLeading;
  Float_t GenRapidityDiff, GendPhiOSll;

  // Readers to access the data (delete the ones you do not need).
  ZZGenSelector(TTree* /*tree*/ = 0) {}
  virtual ~ZZGenSelector() {}
  virtual void Init(TTree* tree) override;
  virtual void SetupNewDirectory() override;

  ClassDefOverride(ZZGenSelector, 0);

protected:
  void LoadBranchesUWVV(Long64_t entry, std::pair<Systematic, std::string> variation) override;
  void LoadBranchesNanoAOD(Long64_t entry, std::pair<Systematic, std::string> variation) override;
  virtual void SetBranchesNanoAOD() override;
  virtual void SetBranchesUWVV() override;

  void SetVariables(Long64_t entry);
  bool ZZSelection();
  bool Z4lSelection();
  bool ZSelection();
  void FillHistograms(Long64_t entry, std::pair<Systematic, std::string> variation) override;
  bool e1e2IsZ1();
  unsigned int GetLheWeightInfo();
  static float deltaPhi(float phi1, float phi2);
  static float deltaEta(float eta1, float eta2);
  static float deltaR(float eta1, float eta2, float phi1, float phi2);
  float PolCosTheta(const TLorentzVector& zzp4, const TLorentzVector& zp4_input, const TLorentzVector& lp4_input) const;
  float PolCosThetaStar(const TLorentzVector& zzp4, const TLorentzVector& zp4_input) const;
  void GetPolarizationVariables();
  void GetPtOrderedPolarizationVariables();
};

#endif
