// color_classifier.h, line for line, with pulses made from the chosen colour.
import { clamp } from '../kit.js';
const WHITE = [25, 28, 22], BLACK = [220, 240, 190]; // pulse lengths over white and black paper

export function levelFromPulse(pulse, white, black) {
  if (!pulse || !white || !black || black <= white) return 0;
  const low = 1 / black, high = 1 / white, level = (1 / pulse - low) / (high - low);
  return level <= 0 ? 0 : level >= 1 ? 255 : Math.floor(level * 255 + 0.5);
}

export function colorName([r, g, b]) {
  const high = Math.max(r, g, b), range = high - Math.min(r, g, b);
  if (high < 45) return 'Black';
  const saturation = Math.trunc(range * 100 / high);
  if (saturation < 18) return high > 170 ? 'White' : 'Grey';
  let hue;
  if (high === r) hue = Math.trunc(60 * (g - b) / range);
  else if (high === g) hue = 120 + Math.trunc(60 * (b - r) / range);
  else hue = 240 + Math.trunc(60 * (r - g) / range);
  if (hue < 0) hue += 360;
  if ((hue < 15 || hue >= 335) && saturation < 55 && high > 150) return 'Pink';
  if (hue < 15 || hue >= 345) return 'Red';
  if (hue < 42) return 'Orange';
  if (hue < 72) return 'Yellow';
  if (hue < 165) return 'Green';
  if (hue < 195) return 'Cyan';
  if (hue < 255) return 'Blue';
  return hue < 300 ? 'Purple' : 'Pink';
}

/** The pulse the sensor would send for a level of 0 to 1 behind one filter. */
const pulseFor = (level, white, black) => Math.max(1, Math.floor(1 / (1 / black + level * (1 / white - 1 / black))));

export default {
  speed: 1,
  note: 'Move the paper away: the levels fall, but the name mostly stays.',
  controls: [
    { type: 'colour', id: 'paper', label: 'Colour of the paper', value: '#e0641e', options: [['Red', '#c62828'], ['Orange', '#e8761c'], ['Yellow', '#f2d024'], ['Green', '#2f9a4b'], ['Cyan', '#25b7c6'], ['Blue', '#2455c4'], ['Purple', '#6f35b5'], ['Pink', '#f08fb0'], ['White', '#fafafa'], ['Black', '#141414']] },
    { type: 'range', id: 'distance', label: 'Distance', min: 10, max: 40, value: 12, unit: 'mm' },
    { type: 'switch', id: 'sensor', label: 'Sensor connected', value: true },
  ],
  create: () => ({ top: '', bottom: '', next: 0 }),
  step(s, c, dt, now) {
    if (now < s.next) return;
    s.next = now + 200;
    if (!c.sensor) { s.top = 'No sensor'; s.bottom = 'Check pin 12'; return; }
    const reach = clamp((10 / c.distance) ** 0.8, 0, 1);
    const rgb = [1, 3, 5].map((at, i) => {
      const pulse = pulseFor(parseInt(c.paper.slice(at, at + 2), 16) / 255 * reach, WHITE[i], BLACK[i]);
      return levelFromPulse(pulse, WHITE[i], BLACK[i]);
    });
    s.top = colorName(rgb);
    s.bottom = rgb.join(' ');
  },
  mount(stage, { lcd, el }, s, c) {
    const paper = el('div', { className: 'paper', role: 'img' });
    const show = lcd(stage);
    stage.prepend(paper);
    return () => {
      show(s.top, s.bottom);
      paper.style.background = c.paper;
      paper.style.scale = 1.1 - c.distance / 100;
      paper.setAttribute('aria-label', `Paper in the colour ${c.paper}`);
    };
  },
};
