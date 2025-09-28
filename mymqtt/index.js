const express = require('express');
const mongoose = require('mongoose');
const bodyParser = require('body-parser');
const mqtt = require('mqtt');
const config = require('./config');
const Data = require('./models/Data'); // Assuming Data model is set up
const dataRouter = require('./routes/data');
const authRouter = require('./routes/auth');
const cors = require('cors');

const app = express();

// Connect to MongoDB
mongoose.connect(config.mongoURI, { useNewUrlParser: true, useUnifiedTopology: true });
const db = mongoose.connection;
db.on('error', console.error.bind(console, 'connection error:'));
db.once('open', () => {
  console.log('Connected to MongoDB');
});

// Middleware
app.use(bodyParser.json());

// Routes
app.use('/api/data', dataRouter);
app.use('/api/auth', authRouter);

// Frontend
app.use(cors({ origin: 'http://localhost:3000' }));

// MQTT Client
const client = mqtt.connect(config.mqttBroker);

client.on('connect', () => {
  console.log('Connected to MQTT Broker');
  client.subscribe(config.mqttTopic, (err) => {
    if (err) {
      console.error('Failed to subscribe to MQTT topic', err);
    }
  });
});

// Handle incoming MQTT messages
client.on('message', async (topic, message) => {
  try {
    const messageString = message.toString();
    let parsedMessage = {};
    let timestamp = new Date();

    // Split message by comma and scan for timestamp
    const parts = messageString.split(',').map(part => part.trim());
    const timestampRegex = /\d{2}:\d{2}:\d{2} on \d{2}:\d{2}:\d{4}/;

    // Extract timestamp if present
    for (let i = 0; i < parts.length; i++) {
      if (timestampRegex.test(parts[i])) {
        timestamp = new Date(parts[i]);
        parts.splice(i, 1);  // Remove the timestamp from parts
        break;
      }
    }

    // Assign each part to the respective field
    parsedMessage = {
      engine_rpm: parts[0] || 'NA',
      speed: parts[1] || 'NA',
      engine_temp: parts[2] || 'NA',
      fuel_pressure: parts[3] || 'NA',
      run_time: parts[4] || 'NA',
      fuel_level_input: parts[5] || 'NA',
      distance_travelled: parts[6] || 'NA',
      absolute_barometric_pressure: parts[7] || 'NA',
      air_temperature: parts[8] || 'NA',
      relative_accelerator_pedal_position: parts[9] || 'NA',
      battery_life: parts[10] || 'NA',
      engine_oil_temp: parts[11] || 'NA',
      engine_fuel_rate: parts[12] || 'NA',
      engine_percent_torque: parts[13] || 'NA',
      engine_run_time: parts[14] || 'NA'
    };

    console.log('Parsed message:', parsedMessage);

    // Save the parsed message to the database
    const dataEntry = new Data({
      topic,
      engine_rpm: parsedMessage.engine_rpm,
      speed: parsedMessage.speed,
      engine_temp: parsedMessage.engine_temp,
      fuel_pressure: parsedMessage.fuel_pressure,
      run_time: parsedMessage.run_time,
      fuel_level_input: parsedMessage.fuel_level_input,
      distance_travelled: parsedMessage.distance_travelled,
      absolute_barometric_pressure: parsedMessage.absolute_barometric_pressure,
      air_temperature: parsedMessage.air_temperature,
      relative_accelerator_pedal_position: parsedMessage.relative_accelerator_pedal_position,
      battery_life: parsedMessage.battery_life,
      engine_oil_temp: parsedMessage.engine_oil_temp,
      engine_fuel_rate: parsedMessage.engine_fuel_rate,
      engine_percent_torque: parsedMessage.engine_percent_torque,
      engine_run_time: parsedMessage.engine_run_time,
      timestamp,
      receivedAt: new Date()
    });

    try {
      await dataEntry.save();
      console.log('Message saved to the database');
    } catch (saveError) {
      console.error('Failed to save message to the database', saveError);
    }

  } catch (error) {
    console.error('Error processing MQTT message:', error);
  }
});

// Start the server
const PORT = process.env.PORT || 3000;
app.listen(PORT, () => {
  console.log(`Server is running on port ${PORT}`);
});
