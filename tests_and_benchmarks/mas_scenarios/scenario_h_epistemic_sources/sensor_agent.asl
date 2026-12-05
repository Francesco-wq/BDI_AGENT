// Sensor agent communicating with the controller by transmitting beliefs and requests.
// Sends tell messages (with source tracked in the receiver as source(sensor_agent))
// and achieve requests.

+!start : true <-
    .print("SensorAgent: Sensor initialization completed.");
    .send(controller, tell, obstacle(north));
    .send(controller, tell, temperature(23.5));
    .send(controller, achieve, start_monitoring).
