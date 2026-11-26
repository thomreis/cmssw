#ifndef Validation_EcalHits_EcalBarrelSimHitsValidation_h
#define Validation_EcalHits_EcalBarrelSimHitsValidation_h

/*
 * \file EcalBarrelSimHitsValidation.h
 *
 * \author C.Rovelli
 *
 */

#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/Records/interface/CaloGeometryRecord.h"

#include "DQMServices/Core/interface/DQMEDAnalyzer.h"

#include "SimDataFormats/CaloHit/interface/PCaloHit.h"
#include "SimDataFormats/CaloHit/interface/PCaloHitContainer.h"
#include "SimDataFormats/ValidationFormats/interface/PValidationFormats.h"

#include <array>
#include <map>
#include <vector>

class EcalBarrelSimHitsValidation : public DQMEDAnalyzer {
  typedef std::map<uint32_t, float, std::less<uint32_t>> MapType;

public:
  typedef dqm::legacy::DQMStore DQMStore;
  typedef dqm::legacy::MonitorElement MonitorElement;

  /// Constructor
  EcalBarrelSimHitsValidation(const edm::ParameterSet &ps);

protected:
  void bookHistograms(DQMStore::IBooker &ib, edm::Run const &, edm::EventSetup const &c) override;

  /// Analyze
  void analyze(const edm::Event &e, const edm::EventSetup &c) override;

private:
  uint32_t getUnitWithMaxEnergy(MapType &themap);

  virtual float energyInMatrixEB(
      int nCellInEta, int nCellInPhi, int centralEta, int centralPhi, int centralZ, MapType &themap);

  std::vector<uint32_t> getIdsAroundMax(
      int nCellInEta, int nCellInPhi, int centralEta, int centralPhi, int centralZ, MapType &themap);

  bool fillEBMatrix(
      int nCellInEta, int nCellInPhi, int CentralEta, int CentralPhi, int CentralZ, MapType &fillmap, MapType &themap);

  float eCluster2x2(MapType &themap);
  float eCluster4x4(float e33, MapType &themap);

  double timeOfFlight(const DetId &detId, CaloSubdetectorGeometry const *geometry) const;

  edm::ESGetToken<CaloGeometry, CaloGeometryRecord> const geoToken_;

  edm::EDGetTokenT<edm::PCaloHitContainer> const ebHitsToken_;
  edm::EDGetTokenT<PEcalValidInfo> const validationCollectionToken_;

  int myEntries_;
  std::array<float, 26> eRLength_;

  MonitorElement *menEBHits_;

  MonitorElement *menEBCrystals_;

  MonitorElement *meEBOccupancy_;

  MonitorElement *meEBLongitudinalShower_;

  MonitorElement *meEBhitTime_;
  MonitorElement *meEBhitJitter_;
  MonitorElement *meEBhitDepth_;
  MonitorElement *meEBhitEnergy_;
  MonitorElement *meEBhitLog10Energy_;
  MonitorElement *meEBhitLog10EnergyNorm_;
  MonitorElement *meEBhitLog10Energy25Norm_;
  MonitorElement *meEBhitEnergy2_;
  MonitorElement *meEBhitEnergyEM_;
  MonitorElement *meEBhitEnergyHad_;

  MonitorElement *meEBcrystalEnergy_;
  MonitorElement *meEBcrystalEnergy2_;

  MonitorElement *meEBe1_;
  MonitorElement *meEBe4_;
  MonitorElement *meEBe9_;
  MonitorElement *meEBe16_;
  MonitorElement *meEBe25_;

  MonitorElement *meEBe1oe4_;
  MonitorElement *meEBe1oe9_;
  MonitorElement *meEBe4oe9_;
  MonitorElement *meEBe9oe16_;
  MonitorElement *meEBe1oe25_;
  MonitorElement *meEBe9oe25_;
  MonitorElement *meEBe16oe25_;

  MonitorElement *meEBCrystalhitTime_;
  MonitorElement *meEBCrystalhitJitter_;
  MonitorElement *meEBCrystalhitEnergy_;
  MonitorElement *meEBCrystalhitEnergy2_;
  MonitorElement *meEBCrystalhitEnergyEM_;
  MonitorElement *meEBCrystalhitEnergyHad_;

  MonitorElement *meEBAPDhitTime_;
  MonitorElement *meEBAPDhitJitter_;
  MonitorElement *meEBAPDhitEnergy_;
  MonitorElement *meEBAPDhitEnergy2_;
  MonitorElement *meEBAPDhitEnergyEM_;
  MonitorElement *meEBAPDhitEnergyHad_;
};

#endif
