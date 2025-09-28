const express = require('express');
const router = express.Router();
const Data = require('../models/Data');
const auth = require('../middleware/auth');

// Get all data (protected)
router.get('/', auth, async (req, res) => {
  try {
    const data = await Data.find().select('-message');
    res.json(data);
  } catch (err) {
    res.status(500).json({ message: err.message });
  }
});

// Get data by parameter (protected)
router.get('/:parameter', auth, async (req, res) => {
  try {
    const data = await Data.find({ [req.params.parameter]: { $exists: true } }).select('-message');
    res.json(data);
  } catch (err) {
    res.status(500).json({ message: err.message });
  }
});

// POST /api/data
router.post('/', async (req, res) => {
  try {
    const {
      topic,
      engine_rpm = 'NA',
      speed = 'NA',
      engine_temp = 'NA',
      fuel_pressure = 'NA',
      run_time = 'NA',
      fuel_level_input = 'NA',
      distance_travelled = 'NA',
      absolute_barometric_pressure = 'NA',
      air_temperature = 'NA',
      relative_accelerator_pedal_position = 'NA',
      battery_life = 'NA',
      engine_oil_temp = 'NA',
      engine_fuel_rate = 'NA',
      engine_percent_torque = 'NA',
      engine_run_time = 'NA',
      timestamp = new Date(),
      receivedAt = new Date()
    } = req.body;

    const newData = new Data({
      topic,
      engine_rpm,
      speed,
      engine_temp,
      fuel_pressure,
      run_time,
      fuel_level_input,
      distance_travelled,
      absolute_barometric_pressure,
      air_temperature,
      relative_accelerator_pedal_position,
      battery_life,
      engine_oil_temp,
      engine_fuel_rate,
      engine_percent_torque,
      engine_run_time,
      timestamp,
      receivedAt
    });

    await newData.save();
    res.status(201).send(newData);
  } catch (err) {
    res.status(400).send(err);
  }
});

module.exports = router;
