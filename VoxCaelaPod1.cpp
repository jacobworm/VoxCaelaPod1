#include "daisy_pod.h"
#include "daisysp.h"
#include "SwellFilter.h"
#include "Control.h"
#include "SwellPedalInput.h"
#include "DelayLineBasic.h"
#include <array>
#include <cstring>

using namespace daisy;
using namespace daisysp;

#define SAMPLE_RATE 		48000 // Set to 48000 or 96000
#define NUM_COLORS 				8

uint32_t software_version_nr = 2;

static Color LEDcolors[NUM_COLORS];
static DaisyPod hw;

static SwellFilter swellFilterL(SAMPLE_RATE);
static SwellFilter swellFilterR(SAMPLE_RATE);

// Delay:
int delayInSamples = 1000;
static float delayBufferL[9600];
static float delayBufferR[9600];
static DelayLineBasic <float> delayLineL(delayBufferL,9600);
static DelayLineBasic <float> delayLineR(delayBufferR,9600);

static Control control(&swellFilterL, &swellFilterR, &hw);

static BiquadParameter m_param;
static int m_band;
static int32_t  inc;

int counter = 0; // Counter for printing parameters every 100 iterations

AnalogControl SwellPedal;
SwellPedalInput swellPedalInput(&SwellPedal);
volatile float swellPedalValue = 1.0f; // Default value for swell pedal (no effect)

// For storring presets
struct settings {
    std::array<SwellFilterParams, 7> bandParams;
    float gainRange_dB;
	// Overload af != operator:
	bool operator==(const settings& other)const{
		return bandParams == other.bandParams &&
		gainRange_dB == other.gainRange_dB
		;
	}
	bool operator!=(const settings& other)const{
		return !(*this == other);
	}
};

struct storedStruct {
    //settings settings_;
	uint32_t version_nr = 2;
	uint32_t activePreset = 0;
	float swellPedalMin = 0.0f;
	float swellPedalMax = 1.0f;
	std::array<settings, 4> storedSettings;

	// Overload af != operator:
	bool operator==(const storedStruct& other)const{
		return version_nr == other.version_nr &&
		activePreset == other.activePreset &&
		swellPedalMin == other.swellPedalMin &&
		swellPedalMax == other.swellPedalMax &&
		storedSettings == other.storedSettings;
		//return std::memcmp(this, &other, sizeof(storedStruct))!=0;
	}  
	bool operator!=(const storedStruct& other)const{
		return !(*this == other);
	}  
};

std::array<settings, 4> loadedSettings; // variable to hold settings loaded from persistent storage.
uint32_t activePreset = 0;

PersistentStorage<storedStruct> storage(hw.seed.qspi);

bool should_save = false;

void Load(){
	storedStruct &localStorage = storage.GetSettings(); // Gets pointer to stored struct
	if (localStorage.version_nr != software_version_nr){
		storage.RestoreDefaults(); // Overwrites stored struct with default values
	}	
	loadedSettings = localStorage.storedSettings; // Loads stored settings
	activePreset = localStorage.activePreset; // Loads number of active preset.
	swellPedalInput.setMax(localStorage.swellPedalMax);
	swellPedalInput.setMin(localStorage.swellPedalMin);
	for (int i=0; i<Num_Bands; i++){ // Setting filters with loaded values.
		//loadedSettings[activePreset].bandParams[i]=swellFilterL.getBandParameters(i);
		swellFilterL.setBandParameters(i,loadedSettings[activePreset].bandParams[i]);
		swellFilterR.setBandParameters(i,loadedSettings[activePreset].bandParams[i]);
		swellFilterL.setGainRange_dB(loadedSettings[activePreset].gainRange_dB);
		swellFilterR.setGainRange_dB(loadedSettings[activePreset].gainRange_dB);
	}
}

void Save(){
	//Update active preset in variable loadedSettings
	for (int i=0; i<Num_Bands; i++){
		loadedSettings[activePreset].bandParams[i]=swellFilterL.getBandParameters(i);
	}
	loadedSettings[activePreset].gainRange_dB=swellFilterL.getGainRange_dB();	
	storedStruct &localStorage = storage.GetSettings();  // Gets pointer to stored struct	
	localStorage.version_nr = software_version_nr;
	localStorage.storedSettings = loadedSettings; // Updating the localStorage settings with the updated loadedSettings
	localStorage.activePreset = activePreset;
	localStorage.swellPedalMin = swellPedalInput.getMin();
	localStorage.swellPedalMax = swellPedalInput.getMax();
	storage.Save(); // storing localStorage to storage
}


void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	hw.ProcessAnalogControls();
	swellPedalValue = swellPedalInput.updatePedalValue();
	swellFilterL.setPedalControl(swellPedalValue);
	swellFilterR.setPedalControl(swellPedalValue);

	for (size_t i = 0; i < size; i++)
	{
		//Filtering, no delay:
		// out[0][i] = swellFilterL.Process(in[0][i]);
		// out[1][i] = swellFilterR.Process(in[1][i]);

		// Pass trough for testing
		// out[0][i] = (in[0][i]);
		// out[1][i] = (in[1][i]);

		// Filtering and delay:
		delayLineL.write(in[0][i]);
		delayLineR.write(in[1][i]);
		float sampleDlyL = delayLineL.read(delayInSamples);
		float sampleDlyR = delayLineR.read(delayInSamples);
		out[0][i] = swellFilterL.Process(sampleDlyL);
		out[1][i] = swellFilterR.Process(sampleDlyR);
	}	
}

int main(void)

{
	LEDcolors[0].Init(Color::PresetColor::RED);
	LEDcolors[1].Init(Color::PresetColor::GREEN);
	LEDcolors[2].Init(Color::PresetColor::BLUE);
	LEDcolors[3].Init(Color::PresetColor::GOLD);
	LEDcolors[4].Init(Color::PresetColor::PURPLE);
	LEDcolors[5].Init(Color::PresetColor::CYAN);
	LEDcolors[6].Init(Color::PresetColor::WHITE);
	LEDcolors[7].Init(Color::PresetColor::OFF);

	
	hw.Init();
	hw.seed.StartLog(false); // Runs log, true makes application wait for USB connection before continuing
	hw.SetAudioBlockSize(4); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	

	// Potentiometer control,
	//From example knob.cpp
	//This is our ADC configuration
	AdcChannelConfig adcConfig[3];
	
	adcConfig[0].InitSingle(seed::D21); // Pod KNOB_1
    adcConfig[1].InitSingle(seed::D15); // Pod KNOB_2
    adcConfig[2].InitSingle(seed::D16); // SwellPedal A7 Pin
	
	//adcConfig.InitSingle(hw.seed.GetPin(16)); // Pin 16 is connected to the A7 pointer on the Daisy Pod.

	//Initialize the adc with the config we just made
	hw.seed.adc.Init(adcConfig, 3);
	
	// Re-point Pod's built-in knobs to the new ADC buffer pointers
    hw.knob1.Init(hw.seed.adc.GetPtr(0), hw.AudioCallbackRate());
    hw.knob2.Init(hw.seed.adc.GetPtr(1), hw.AudioCallbackRate());

	// Initialize AnalogControl object SwellPedal with ADC pointer and sample rate
	SwellPedal.Init(hw.seed.adc.GetPtr(2), hw.AudioCallbackRate(), false, false, 0.002f); 
	swellFilterL.Init(SAMPLE_RATE);
	swellFilterR.Init(SAMPLE_RATE);

	// Initialize storage with default settings (Could be moved to a storageInit function.)

	SwellFilterParams default_SwellFilterParams[Num_Bands] = {
            { 0.0f, 20.0f, 0.7071f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 200.0f, 0.7f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 400.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 800.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1600.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 3200.0f, 0.7f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 20000.0f, 0.7071f, 0.0f, 0.0f, 0.0f }
        };
	
	std::array<settings, 4> defaultSettings;
	for(int i=0; i < 4; i++){
		defaultSettings[i].gainRange_dB=0.0f;
		for (int j=0; j < Num_Bands; j++){
			defaultSettings[i].bandParams[j]=default_SwellFilterParams[j];
		}
	}
	storedStruct defaultStoredStruct;
	defaultStoredStruct.version_nr = software_version_nr;
	defaultStoredStruct.activePreset = 0;
	defaultStoredStruct.storedSettings = defaultSettings;
	defaultStoredStruct.swellPedalMax=1.0f;
	defaultStoredStruct.swellPedalMin=0.0f;
	storage.Init(defaultStoredStruct);
	Load(); //Settings from storage are loaded and set in SwellFilters

	hw.StartAdc();
	hw.StartAudio(AudioCallback);

	// Calibrate swell pedal if both buttons pressed on startup:
	System::Delay(1000); // Let hardware stabilise
	// Giv debounce 50 ms til at registrere knapperne ved opstart
	for (int i = 0; i < 50; i++) {
		hw.ProcessDigitalControls();
		System::Delay(1);
	}
	if((hw.button1.Pressed() && hw.button2.Pressed()) || (hw.button2.RisingEdge() && hw.button1.RisingEdge())) { // By pressing both buttons at the same time, callibrate the swell pedal input
		hw.led1.SetColor(LEDcolors[2]); // Set LED1 to BLUE
		hw.led2.SetColor(LEDcolors[2]); // Set LED1 to BLUE
		hw.UpdateLeds();
		swellPedalInput.calibratePedal();
		hw.seed.PrintLine("Callibration in process");
		System::Delay(3000);
	}

	

	while(1) {

		// Buttons and encoder control:::::::::::

		//hw.ProcessDigitalControls();
		//hw.ProcessAllControls(); // Process all controls (buttons, encoder, knobs, etc.)
		hw.ProcessDigitalControls(); // Process digital controls (buttons, encoder). Debounce is called in this function.
		//swellPedalValue = swellPedalInput.updatePedalValue();

		// Encoder control
		//hw.encoder.Debounce();
    	inc = hw.encoder.Increment();
		if (inc < 0) {
			control.decreaseParameterValue();
		}
		else if (inc > 0) {
			control.increaseParameterValue();
		}

		// Button 1 control, Band selection
		if (hw.button1.RisingEdge()) {
			control.setBand();
		}
		// Button 2 control, Parameter selection
		if (hw.button2.RisingEdge()) {
			control.setParameter();
		}
		
		if(hw.button1.Pressed() && hw.encoder.RisingEdge()){
			Save();
			for(int i = 0; i<5; i++){
				hw.led2.SetColor(LEDcolors[0]); hw.UpdateLeds();
				System::Delay(500);
				hw.led2.SetColor(LEDcolors[1]); hw.UpdateLeds();
				System::Delay(500);
			}
		}

		// LED control:::::::::::::::::::::::::::

		hw.ClearLeds();
		// LED control, led2, Parameter selection
		m_param = control.getCurrentParameter();
		switch (m_param) {
        case GAIN:
            hw.led2.SetColor(LEDcolors[0]); // Set LED2 to RED for GAIN
            break;
        case FREQ:
            hw.led2.SetColor(LEDcolors[1]); // Set LED2 to GREEN for FREQ
            break;
        case Q:
            hw.led2.SetColor(LEDcolors[2]); // Set LED2 to BLUE for Q
            break;        
        case G_RANGE:
            hw.led2.SetColor(LEDcolors[3]); // Set LED2 to GOLD for G_RANGE
            break;
        case F_RANGE:
            hw.led2.SetColor(LEDcolors[4]); // Set LED2 to PURPLE for F_RANGE
            break;
        case Q_RANGE:
            hw.led2.SetColor(LEDcolors[5]); // Set LED2 to CYAN for Q_RANGE
            break;
		}
		// LED control, led1, Band selection
		m_band = control.getCurrentBand();
		switch (m_band){
			case 0:
			hw.led1.SetColor(LEDcolors[0]); // Set LED1 to RED for Band 0
			break;
			case 1:
			hw.led1.SetColor(LEDcolors[1]); // Set LED1 to GREEN for Band 1
			break;
			case 2:
			hw.led1.SetColor(LEDcolors[2]); // Set LED1 to BLUE for Band 2
			break;
			case 3:
			hw.led1.SetColor(LEDcolors[3]); // Set LED1 to GOLD for Band 3
			break;
			case 4:
			hw.led1.SetColor(LEDcolors[4]); // Set LED1 to PURPLE for Band 4
			break;
			case 5:
			hw.led1.SetColor(LEDcolors[5]); // Set LED1 to CYAN for Band 5
			break;
			case 6:
			hw.led1.SetColor(LEDcolors[6]); // Set LED1 to WHITE for Band 6
			break;
		}
		hw.UpdateLeds();
		if (counter % 200000 == 0) { // Print parameters every 10000 iterations
			control.printParameters();
			counter = 0; // Reset counter after printing
		}
		counter++;
		//wait 1 ms
        //System::Delay(100);
	}
}