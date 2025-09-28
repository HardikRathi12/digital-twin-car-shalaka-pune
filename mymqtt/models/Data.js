const mongoose = require('mongoose');

const dataSchema = new mongoose.Schema({
  topic: { type: String, required: true },
  engine_rpm: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  speed: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  engine_temp: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  fuel_pressure: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  run_time: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  fuel_level_input: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  distance_travelled: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  absolute_barometric_pressure: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  air_temperature: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  relative_accelerator_pedal_position: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  battery_life: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  engine_oil_temp: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  engine_fuel_rate: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  engine_percent_torque: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  engine_run_time: { type: mongoose.Schema.Types.Mixed, default: 'NA' },
  timestamp: { type: Date, default: Date.now },
  receivedAt: { type: Date, default: Date.now }
}, {versionKey: false});

module.exports = mongoose.model('Data', dataSchema);
