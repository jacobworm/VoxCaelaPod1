#include "daisy_pod.h"
#include "daisysp.h"
#include "SwellFilter.h"
#include "Control.h"

using namespace daisy;
using namespace daisysp;

#define SAMPLE_RATE 		48000 // Set to 48000 or 96000
#define NUM_COLORS 				7

static Color LEDcolors[NUM_COLORS];
static DaisyPod hw;

static SwellFilter swellFilterL(SAMPLE_RATE);
static SwellFilter swellFilterR(SAMPLE_RATE);
static Control control(&swellFilterL, &swellFilterR, &hw);



void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	hw.ProcessAllControls();
	for (size_t i = 0; i < size; i++)
	{
		out[0][i] = swellFilterL.Process(in[0][i]);
		out[1][i] = swellFilterR.Process(in[1][i]);
	}
}

int main(void)

{
	hw.Init();
	
	LEDcolors[0].Init(Color::PresetColor::RED);
	LEDcolors[1].Init(Color::PresetColor::GOLD);
	LEDcolors[2].Init(Color::PresetColor::GREEN);
	LEDcolors[3].Init(Color::PresetColor::BLUE);
	LEDcolors[4].Init(Color::PresetColor::PURPLE);
	LEDcolors[5].Init(Color::PresetColor::WHITE);
	LEDcolors[6].Init(Color::PresetColor::OFF);

	hw.SetAudioBlockSize(4); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	hw.StartAdc();
	hw.StartAudio(AudioCallback);
	while(1) {}
}
