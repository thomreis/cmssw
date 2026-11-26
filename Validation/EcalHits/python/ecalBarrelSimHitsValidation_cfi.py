import FWCore.ParameterSet.Config as cms

from DQMServices.Core.DQMEDAnalyzer import DQMEDAnalyzer
ecalBarrelSimHitsValidation = DQMEDAnalyzer("EcalBarrelSimHitsValidation",
    validationCollection = cms.InputTag('g4SimHits', 'EcalValidInfo'),
    ebHitsCollection = cms.InputTag('g4SimHits', 'EcalHitsEB')
)
