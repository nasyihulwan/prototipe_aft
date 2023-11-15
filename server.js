const { SerialPort } = require('serialport');
const { ReadlineParser } = require('@serialport/parser-readline');
const express = require('express');
const { Server } = require('socket.io');
const http = require('http');
const app = express();

const server = http.createServer(app);
const io = new Server(server);

const PORT = 3000;

app.use(express.json());
app.get('/', (req, res) => {
  res.sendFile(__dirname + '/views/index.html');
});

io.on('connection', (socket) => {
  console.log('connected');
  socket.on('disconnect', () => {
    console.log('disconnect');
  });
});

app.listen(PORT, () => {
  console.log(`Server on!, Listening on port ${PORT}`);
});

// konektifitas dari arduino
const port = new SerialPort({
  path: 'COM6',
  baudRate: 9600,
});

// parsing data dari arduino
const parser = port.pipe(new ReadlineParser({ delimiter: '\r\n' }));

// tangkap data dari arduino
parser.on('data', (result) => {
  console.log('data dari arduino -> ', result);
  io.emit('data', { data: result });
});

app.post('/aftApi', (req, res) => {
  const data = req.body.data;
  port.write(data, (err) => {
    if (err) {
      console.log('err: ', err);
      res.status(500).json({ error: 'write data error' });
    }
    console.log('data terkirim ke arduino => ', data);
    res.end();
  });
});