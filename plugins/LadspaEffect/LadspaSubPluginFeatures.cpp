/*
 * LadspaSubPluginFeatures.cpp - derivation from
 *                               Plugin::Descriptor::SubPluginFeatures for
 *                               hosting LADSPA-plugins
 *
 * Copyright (c) 2006-2007 Danny McRae <khjklujn/at/users.sourceforge.net>
 * Copyright (c) 2006-2014 Tobias Doerffel <tobydox/at/users.sourceforge.net>
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program (see COPYING); if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA.
 *
 */

#include "LadspaSubPluginFeatures.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QObject>
#include <qobject.h>

#include "Engine.h"
#include "Ladspa2LMMS.h"
#include "LadspaBase.h"
#include "Plugin.h"
#include "lmms_constants.h"

namespace lmms {

const std::map<QString, Plugin::DefaultEffectCategories> defaultLadspaPlugins = {
	{"4 x 4 pole allpass", Plugin::DefaultEffectCategories::Filter},
	{"AM pitchshifter", Plugin::DefaultEffectCategories::Pitch},
	{"Aliasing", Plugin::DefaultEffectCategories::Distortion},
	{"Allpass delay line, cubic spline interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Allpass delay line, linear interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Allpass delay line, noninterpolating", Plugin::DefaultEffectCategories::Delay},
	{"Amplifier (Mono)", Plugin::DefaultEffectCategories::Amplifier},
	{"Amplifier (Stereo)", Plugin::DefaultEffectCategories::Amplifier},
	{"Artificial latency", Plugin::DefaultEffectCategories::Other},
	{"Audio Divider (Suboctave Generator)", Plugin::DefaultEffectCategories::Distortion},
	{"Auto phaser", Plugin::DefaultEffectCategories::Phaser},
	{"Barry's Satan Maximiser", Plugin::DefaultEffectCategories::Distortion},
	{"C* AmpIII - Tube amp", Plugin::DefaultEffectCategories::Amplifier},
	{"C* AmpIV - Tube amp + tone controls", Plugin::DefaultEffectCategories::Amplifier},
	{"C* AmpV - Tube amp", Plugin::DefaultEffectCategories::Amplifier},
	{"C* AmpVTS - Tube amp + Tone stack", Plugin::DefaultEffectCategories::Amplifier},
	{"C* AutoFilter - Self-modulating resonant filter", Plugin::DefaultEffectCategories::Filter},
	{"C* AutoWah - Resonant envelope-following filter", Plugin::DefaultEffectCategories::Wah},
	{"C* CabinetI - Loudspeaker cabinet emulation", Plugin::DefaultEffectCategories::Amplifier},
	{"C* CabinetII - Refined loudspeaker cabinet emulation", Plugin::DefaultEffectCategories::Amplifier},
	{"C* CabinetIII - Simplistic loudspeaker cabinet emulation", Plugin::DefaultEffectCategories::Amplifier},
	{"C* CabinetIV - Idealised loudspeaker cabinet", Plugin::DefaultEffectCategories::Amplifier},
	{"C* ChorusI - Mono chorus/flanger", Plugin::DefaultEffectCategories::Chorus},
	{"C* ChorusII - Mono chorus/flanger modulated by a fractal", Plugin::DefaultEffectCategories::Chorus},
	{"C* Clip - Hard clipper, 8x oversampled", Plugin::DefaultEffectCategories::Distortion},
	{"C* Compress - Mono compressor", Plugin::DefaultEffectCategories::Compressor},
	{"C* CompressX2 - Stereo compressor and saturating limiter", Plugin::DefaultEffectCategories::Compressor},
	{"C* Eq - 10-band equalizer", Plugin::DefaultEffectCategories::Equalization},
	{"C* Eq10 - 10-band equaliser", Plugin::DefaultEffectCategories::Equalization},
	{"C* Eq10X2 - Stereo 10-band equaliser", Plugin::DefaultEffectCategories::Equalization},
	{"C* Eq2x2 - stereo 10-band equalizer", Plugin::DefaultEffectCategories::Equalization},
	{"C* Eq4p - 4-band parametric shelving equaliser", Plugin::DefaultEffectCategories::Equalization},
	{"C* EqFA4p - 4-band parametric eq", Plugin::DefaultEffectCategories::Equalization},
	{"C* Narrower - Stereo image width reduction", Plugin::DefaultEffectCategories::Stereo},
	{"C* Noisegate - Attenuating hum and noise", Plugin::DefaultEffectCategories::Gate},
	{"C* PhaserI - Mono phaser", Plugin::DefaultEffectCategories::Phaser},
	{"C* PhaserII - Mono phaser modulated by a Lorenz fractal", Plugin::DefaultEffectCategories::Phaser},
	{"C* Plate2x2 - Versatile plate reverb, stereo inputs", Plugin::DefaultEffectCategories::Reverb},
	{"C* PlateX2 - Versatile plate reverb, stereo inputs", Plugin::DefaultEffectCategories::Reverb},
	{"C* PreampIII - Tube preamp emulation", Plugin::DefaultEffectCategories::Amplifier},
	{"C* PreampIV - Tube preamp emulation + tone controls", Plugin::DefaultEffectCategories::Amplifier},
	{"C* Saturate - Various static nonlinearities, 8x oversampled", Plugin::DefaultEffectCategories::Distortion},
	{"C* Spice - Not an exciter", Plugin::DefaultEffectCategories::Equalization},
	{"C* SpiceX2 - Not an exciter either", Plugin::DefaultEffectCategories::Equalization},
	{"C* SweepVFI - Resonant filter swept by a Lorenz fractal", Plugin::DefaultEffectCategories::Filter},
	{"C* SweepVFII - Resonant filter, f and Q swept by a Lorenz fractal", Plugin::DefaultEffectCategories::Filter},
	{"C* ToneStack - Tone stack emulation", Plugin::DefaultEffectCategories::Filter},
	{"C* ToneStackLT - Tone stack emulation, lattice filter 44.1", Plugin::DefaultEffectCategories::Filter},
	{"Calf Analyzer LADSPA", Plugin::DefaultEffectCategories::Tool},
	{"Calf Bass Enhancer LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Compensation Delay Line LADSPA", Plugin::DefaultEffectCategories::Delay},
	{"Calf Compressor LADSPA", Plugin::DefaultEffectCategories::Compressor},
	{"Calf Crusher LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Deesser LADSPA", Plugin::DefaultEffectCategories::Deesser},
	{"Calf Emphasis LADSPA", Plugin::DefaultEffectCategories::Filter},
	{"Calf Envelope Filter LADSPA", Plugin::DefaultEffectCategories::Wah},
	{"Calf Equalizer 12 Band LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Equalizer 30 Band LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Equalizer 5 Band LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Equalizer 8 Band LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Exciter LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Filter LADSPA", Plugin::DefaultEffectCategories::Filter},
	{"Calf Filterclavier LADSPA", Plugin::DefaultEffectCategories::Filter},
	{"Calf Flanger LADSPA", Plugin::DefaultEffectCategories::Flanger},
	{"Calf Gate LADSPA", Plugin::DefaultEffectCategories::Gate},
	{"Calf Haas Stereo Enhancer LADSPA", Plugin::DefaultEffectCategories::Stereo},
	{"Calf Limiter LADSPA", Plugin::DefaultEffectCategories::Limiter},
	{"Calf Mono Compressor LADSPA", Plugin::DefaultEffectCategories::Compressor},
	{"Calf Multi Chorus LADSPA", Plugin::DefaultEffectCategories::Chorus},
	{"Calf Multi Spread LADSPA", Plugin::DefaultEffectCategories::Stereo},
	{"Calf Multiband Compressor LADSPA", Plugin::DefaultEffectCategories::Compressor},
	{"Calf Multiband Enhancer LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Multiband Gate LADSPA", Plugin::DefaultEffectCategories::Gate},
	{"Calf Multiband Limiter LADSPA", Plugin::DefaultEffectCategories::Limiter},
	{"Calf Phaser LADSPA", Plugin::DefaultEffectCategories::Phaser},
	{"Calf Psychoachoustic Clipper LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Pulsator LADSPA", Plugin::DefaultEffectCategories::Stereo},
	{"Calf Reverb LADSPA", Plugin::DefaultEffectCategories::Reverb},
	{"Calf Reverse Delay LADSPA", Plugin::DefaultEffectCategories::Delay},
	{"Calf Ring Modulator LADSPA", Plugin::DefaultEffectCategories::LowFrequencyOscillator},
	{"Calf Rotary Speaker LADSPA", Plugin::DefaultEffectCategories::Stereo},
	{"Calf Saturator LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Sidechain Compressor LADSPA", Plugin::DefaultEffectCategories::Compressor},
	{"Calf Sidechain Gate LADSPA", Plugin::DefaultEffectCategories::Gate},
	{"Calf Sidechain Limiter LADSPA", Plugin::DefaultEffectCategories::Limiter},
	{"Calf Stereo Tools LADSPA", Plugin::DefaultEffectCategories::Stereo},
	{"Calf Tape Simulator LADSPA", Plugin::DefaultEffectCategories::Distortion},
	{"Calf Transient Designer LADSPA", Plugin::DefaultEffectCategories::Equalization},
	{"Calf Vintage Delay LADSPA", Plugin::DefaultEffectCategories::Delay},
	{"Canyon Delay", Plugin::DefaultEffectCategories::Delay},
	{"Chebyshev distortion", Plugin::DefaultEffectCategories::Distortion},
	{"Comb Filter", Plugin::DefaultEffectCategories::Filter},
	{"Comb delay line, cubic spline interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Comb delay line, linear interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Comb delay line, noninterpolating", Plugin::DefaultEffectCategories::Delay},
	{"Constant Signal Generator", Plugin::DefaultEffectCategories::Tool},
	{"Crossover distortion", Plugin::DefaultEffectCategories::Distortion},
	{"DC Offset Remover", Plugin::DefaultEffectCategories::Tool},
	{"DJ EQ", Plugin::DefaultEffectCategories::Equalization},
	{"DJ EQ (mono)", Plugin::DefaultEffectCategories::Equalization},
	{"DJ flanger", Plugin::DefaultEffectCategories::Flanger},
	{"Debug Plugin", Plugin::DefaultEffectCategories::Tool},
	{"Decimator", Plugin::DefaultEffectCategories::Distortion},
	{"Declipper", Plugin::DefaultEffectCategories::Distortion},
	{"Delayorama", Plugin::DefaultEffectCategories::Delay},
	{"Diode Processor", Plugin::DefaultEffectCategories::Distortion},
	{"Disintegrator", Plugin::DefaultEffectCategories::Distortion},
	{"Dyson compressor", Plugin::DefaultEffectCategories::Compressor},
	{"Echo Delay Line (Maximum Delay 0.01s)", Plugin::DefaultEffectCategories::Delay},
	{"Echo Delay Line (Maximum Delay 0.1s)", Plugin::DefaultEffectCategories::Delay},
	{"Echo Delay Line (Maximum Delay 1s)", Plugin::DefaultEffectCategories::Delay},
	{"Echo Delay Line (Maximum Delay 5s)", Plugin::DefaultEffectCategories::Delay},
	{"Echo Delay Line (Maximum Delay 60s)", Plugin::DefaultEffectCategories::Delay},
	{"Exponential signal decay", Plugin::DefaultEffectCategories::Delay},
	{"Fast Lookahead limiter", Plugin::DefaultEffectCategories::Limiter},
	{"Fast overdrive", Plugin::DefaultEffectCategories::Distortion},
	{"Feedback Delay Line (Maximum Delay 0.01s)", Plugin::DefaultEffectCategories::Delay},
	{"Feedback Delay Line (Maximum Delay 0.1s)", Plugin::DefaultEffectCategories::Delay},
	{"Feedback Delay Line (Maximum Delay 1s)", Plugin::DefaultEffectCategories::Delay},
	{"Feedback Delay Line (Maximum Delay 5s)", Plugin::DefaultEffectCategories::Delay},
	{"Feedback Delay Line (Maximum Delay 60s)", Plugin::DefaultEffectCategories::Delay},
	{"Flanger", Plugin::DefaultEffectCategories::Flanger},
	{"Foldover distortion", Plugin::DefaultEffectCategories::Distortion},
	{"Fractionally Addressed Delay Line", Plugin::DefaultEffectCategories::Delay},
	{"Freeverb (Version 3)", Plugin::DefaultEffectCategories::Reverb},
	{"GLAME Butterworth Highpass", Plugin::DefaultEffectCategories::Filter},
	{"GLAME Butterworth Lowpass", Plugin::DefaultEffectCategories::Filter},
	{"GSM simulator", Plugin::DefaultEffectCategories::Distortion},
	{"Gate", Plugin::DefaultEffectCategories::Gate},
	{"Giant Flange", Plugin::DefaultEffectCategories::Flanger},
	{"Glame Bandpass Analog Filter", Plugin::DefaultEffectCategories::Filter},
	{"Glame Bandpass Filter", Plugin::DefaultEffectCategories::Filter},
	{"Glame Highpass Filter", Plugin::DefaultEffectCategories::Filter},
	{"Glame Lowpass Filter", Plugin::DefaultEffectCategories::Filter},
	{"Gong beater", Plugin::DefaultEffectCategories::Other},
	{"Gong model", Plugin::DefaultEffectCategories::Other},
	{"Granular Scatter Processor", Plugin::DefaultEffectCategories::Stereo},
	{"Hard Gate", Plugin::DefaultEffectCategories::Gate},
	{"Hard Limiter", Plugin::DefaultEffectCategories::Limiter},
	{"Harmonic generator", Plugin::DefaultEffectCategories::Other},
	{"Hermes Filter", Plugin::DefaultEffectCategories::Filter},
	{"High Pass Filter (One Pole)", Plugin::DefaultEffectCategories::Filter},
	{"Higher Quality Pitch Scaler", Plugin::DefaultEffectCategories::Pitch},
	{"Identity (Audio)", Plugin::DefaultEffectCategories::Tool},
	{"Impulse convolver", Plugin::DefaultEffectCategories::Reverb},
	{"Inverter", Plugin::DefaultEffectCategories::Tool},
	{"Karaoke", Plugin::DefaultEffectCategories::Tool},
	{"L/C/R Delay", Plugin::DefaultEffectCategories::Delay},
	{"LFO Phaser", Plugin::DefaultEffectCategories::Phaser},
	{"LS Filter", Plugin::DefaultEffectCategories::Filter},
	{"Lo Fi", Plugin::DefaultEffectCategories::Distortion},
	{"Low Pass Filter (One Pole)", Plugin::DefaultEffectCategories::Filter},
	{"Mag's Notch Filter", Plugin::DefaultEffectCategories::Filter},
	{"Matrix Spatialiser", Plugin::DefaultEffectCategories::Stereo},
	{"Modulatable delay", Plugin::DefaultEffectCategories::Delay},
	{"Multiband EQ", Plugin::DefaultEffectCategories::Equalization},
	{"Multivoice Chorus", Plugin::DefaultEffectCategories::Chorus},
	{"Pitch Scaler", Plugin::DefaultEffectCategories::Pitch},
	{"Pointer cast distortion", Plugin::DefaultEffectCategories::Distortion},
	{"Rate shifter", Plugin::DefaultEffectCategories::Pitch},
	{"Retro Flanger", Plugin::DefaultEffectCategories::Flanger},
	{"Reverse Delay (5s max)", Plugin::DefaultEffectCategories::Delay},
	{"Ringmod with LFO", Plugin::DefaultEffectCategories::LowFrequencyOscillator},
	{"Ringmod with two inputs", Plugin::DefaultEffectCategories::LowFrequencyOscillator},
	{"SC1", Plugin::DefaultEffectCategories::Compressor},
	{"SC4", Plugin::DefaultEffectCategories::Compressor},
	{"SC4 mono", Plugin::DefaultEffectCategories::Compressor},
	{"SE4", Plugin::DefaultEffectCategories::Stereo},
	{"Signal sifter", Plugin::DefaultEffectCategories::Distortion},
	{"Simple Compressor (Peak Envelope Tracking)", Plugin::DefaultEffectCategories::Compressor},
	{"Simple Compressor (RMS Envelope Tracking)", Plugin::DefaultEffectCategories::Compressor},
	{"Simple Expander (Peak Envelope Tracking)", Plugin::DefaultEffectCategories::Stereo},
	{"Simple Expander (RMS Envelope Tracking)", Plugin::DefaultEffectCategories::Stereo},
	{"Simple Limiter (Peak Envelope Tracking)", Plugin::DefaultEffectCategories::Limiter},
	{"Simple Limiter (RMS Envelope Tracking)", Plugin::DefaultEffectCategories::Limiter},
	{"Simple amplifier", Plugin::DefaultEffectCategories::Amplifier},
	{"Simple delay line, cubic spline interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Simple delay line, linear interpolation", Plugin::DefaultEffectCategories::Delay},
	{"Simple delay line, noninterpolating", Plugin::DefaultEffectCategories::Delay},
	{"Single band parametric", Plugin::DefaultEffectCategories::Filter},
	{"Sinus wavewrapper", Plugin::DefaultEffectCategories::Distortion},
	{"Smooth Decimator", Plugin::DefaultEffectCategories::Distortion},
	{"State Variable Filter", Plugin::DefaultEffectCategories::Filter},
	{"Stereo Gate", Plugin::DefaultEffectCategories::Gate},
	{"TAP AutoPanner", Plugin::DefaultEffectCategories::Stereo},
	{"TAP Chorus/Flanger", Plugin::DefaultEffectCategories::Flanger},
	{"TAP DeEsser", Plugin::DefaultEffectCategories::Deesser},
	{"TAP Dynamics (M)", Plugin::DefaultEffectCategories::Distortion},
	{"TAP Dynamics (St)", Plugin::DefaultEffectCategories::Distortion},
	{"TAP Equalizer", Plugin::DefaultEffectCategories::Equalization},
	{"TAP Equalizer/BW", Plugin::DefaultEffectCategories::Equalization},
	{"TAP Fractal Doubler", Plugin::DefaultEffectCategories::Delay},
	{"TAP Pink/Fractal Noise", Plugin::DefaultEffectCategories::Noise},
	{"TAP Pitch Shifter", Plugin::DefaultEffectCategories::Pitch},
	{"TAP Reflector", Plugin::DefaultEffectCategories::Delay},
	{"TAP Reverberator", Plugin::DefaultEffectCategories::Delay},
	{"TAP Rotary Speaker", Plugin::DefaultEffectCategories::Stereo},
	{"TAP Scaling Limiter", Plugin::DefaultEffectCategories::Limiter},
	{"TAP Sigmoid Booster", Plugin::DefaultEffectCategories::Equalization},
	{"TAP Stereo Echo", Plugin::DefaultEffectCategories::Stereo},
	{"TAP Tremolo", Plugin::DefaultEffectCategories::Pitch},
	{"TAP TubeWarmth", Plugin::DefaultEffectCategories::Amplifier},
	{"TAP Vibrato", Plugin::DefaultEffectCategories::Pitch},
	{"Tape Delay Simulation", Plugin::DefaultEffectCategories::Delay},
	{"Transient mangler", Plugin::DefaultEffectCategories::Other},
	{"Triple band parametric with shelves", Plugin::DefaultEffectCategories::Equalization},
	{"VCF 303", Plugin::DefaultEffectCategories::Filter},
	{"Valve rectifier", Plugin::DefaultEffectCategories::Distortion},
	{"Valve saturation", Plugin::DefaultEffectCategories::Distortion},
	{"Vocoder", Plugin::DefaultEffectCategories::Vocoder},
	{"VyNil (Vinyl Effect)", Plugin::DefaultEffectCategories::Distortion},
	{"Wave Shaper (Sine-Based)", Plugin::DefaultEffectCategories::Distortion},
	{"Wave shaper", Plugin::DefaultEffectCategories::Distortion},
	{"z-1", Plugin::DefaultEffectCategories::Delay},
};

LadspaSubPluginFeatures::LadspaSubPluginFeatures(Plugin::Type _type)
	: SubPluginFeatures(_type)
{
}

QString LadspaSubPluginFeatures::displayName(const Plugin::Descriptor::SubPluginFeatures::Key& k) const
{
	const ladspa_key_t& lkey = subPluginKeyToLadspaKey(&k);
	Ladspa2LMMS* lm = Engine::getLADSPAManager();
	return lm->getName(lkey);
}

void LadspaSubPluginFeatures::fillDescriptionWidget(QWidget* _parent, const Key* _key) const
{
	const ladspa_key_t& lkey = subPluginKeyToLadspaKey(_key);
	Ladspa2LMMS* lm = Engine::getLADSPAManager();
	const auto ldesc = lm->getDescription(lkey);

	// HACK: Markup inside translation strings due to RTL not being handled correctly.
	// Move the markup out of the translation strings and into the QString template as soon as RTL layout works properly
	auto labelText = QString{
		"<p>%1%2</p>" // Name
		"<p>%3<code>%4</code></p>" // File
		"<p>%5%6</p>" // Author
		"<p>%7%8</p>" // Copyright
		"<p>%9%10</p>" // Channels
	}.arg(
		QWidget::tr("<b>Name: </b>"), lm->getName(lkey),
		QWidget::tr("<b>File: </b>"), lkey.first,
		QWidget::tr("<b>Author: </b>"), lm->getMaker(lkey).replace(" at ", "@").replace(" dot ", ".").toHtmlEscaped(),
		QWidget::tr("<b>Copyright: </b>"), lm->getCopyright(lkey),
		QWidget::tr("<b>Channels: </b>"), QWidget::tr("%1 in, %2 out").arg(ldesc->inputChannels).arg(ldesc->outputChannels)
	);

	if (lm->hasRealTimeDependency(lkey))
	{
		labelText += QString{"<p>%1%2</p>"}.arg(QWidget::tr("<b>Real-time Dependency: </b>"),
			QWidget::tr("This plugin has a real-time dependency (e.g. listens to a MIDI device) so its output must "
						"not be cached or subject to significant latency."));
	}

	if (!lm->isRealTimeCapable(lkey))
	{
		labelText += QString{"<p>%1%2</p>"}.arg(QWidget::tr("<b>Not Real-time Capable: </b>"),
			QWidget::tr("This plugin is not suitable for use in a &lsquo;hard real-time&rsquo; environment."));
	}

	auto label = new QLabel(labelText, _parent);
	label->setWordWrap(true);
}

void LadspaSubPluginFeatures::listSubPluginKeys(const Plugin::Descriptor* _desc, KeyList& _kl) const
{
	Ladspa2LMMS* lm = Engine::getLADSPAManager();

	l_sortable_plugin_t plugins;
	switch (m_type)
	{
	case Plugin::Type::Instrument:
		plugins = lm->getInstruments();
		break;
	case Plugin::Type::Effect:
		plugins = lm->getValidEffects();
		// plugins += lm->getInvalidEffects();
		break;
	case Plugin::Type::Tool:
		plugins = lm->getAnalysisTools();
		break;
	case Plugin::Type::Other:
		plugins = lm->getOthers();
		break;
	default:
		break;
	}

	for (l_sortable_plugin_t::const_iterator it = plugins.begin(); it != plugins.end(); ++it)
	{
		if (lm->getDescription((*it).second)->inputChannels <= DEFAULT_CHANNELS)
		{
			_kl.push_back(ladspaKeyToSubPluginKey(_desc, (*it).first, (*it).second));
		}
	}
}

QString getDefaultCategory(const Plugin::Descriptor* descriptor)
{
	if (defaultLadspaPlugins.find(descriptor->name) != defaultLadspaPlugins.end())
	{
		return QObject::tr(Plugin::effectCategoriesLabels.at(defaultLadspaPlugins.at(descriptor->name)));
	}
	return QObject::tr(Plugin::effectCategoriesLabels.at(Plugin::DefaultEffectCategories::Other));
}

ladspa_key_t LadspaSubPluginFeatures::subPluginKeyToLadspaKey(const Key* _key)
{
	QString file = _key->attributes["file"];
	return (ladspa_key_t(file.remove(QRegularExpression("\\.so$")).remove(QRegularExpression("\\.dll$")) +
#if defined(LMMS_BUILD_WIN32) || defined(LMMS_BUILD_CYGWIN)
			".dll"
#else
			".so"
#endif
		,
		_key->attributes["plugin"]));
}

} // namespace lmms
