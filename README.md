# MQTT_IoT
My self-hosted MQTT environment for IoT sensor data. Wifi-enabled boards produce MQTT messages directly. 433MHz- and z-wave signals are bridged to MQTT messages.

![Alt text](https://larsbergqvist.files.wordpress.com/2017/03/mqtt_environment_ha.jpg?w=616 "Self-hosted MQTT")

See these blog posts:
<p>https://larsbergqvist.wordpress.com/2016/06/24/a-self-hosted-mqtt-environment-for-internet-of-things-part-1/
<p>https://larsbergqvist.wordpress.com/2016/06/24/a-self-hosted-mqtt-environment-for-internet-of-things-part-2/
<p>https://larsbergqvist.wordpress.com/2016/06/26/a-self-hosted-mqtt-environment-for-internet-of-things-part-3/
<p>https://larsbergqvist.wordpress.com/2016/07/10/a-web-app-for-iot-data-visualization/
<p>https://larsbergqvist.wordpress.com/2016/10/26/radio-chirp-data-incorporated-in-an-mqtt-environment/
<p>https://larsbergqvist.wordpress.com/2016/07/25/a-low-energy-open-door-detector-with-radio-signals-and-mqtt/
<p>https://larsbergqvist.wordpress.com/2017/02/07/home-assistant-getting-started-and-using-mqtt-sensors/
<p>https://larsbergqvist.wordpress.com/2017/03/02/influxdb-and-grafana-for-sensor-time-series/
<p>https://larsbergqvist.wordpress.com/2017/03/26/the-sensor433-library-and-geeetech-transmitters-and-receivers/

## InfluxDB 2.x subscriber

`Subscribers/subscriber_influxdb.py` uses the InfluxDB 2.x Python client. Set
the constants in `Subscribers/influxdb_credentials.py` before running it.
`INFLUXDB_TOKEN` should be an API token with write access to the target bucket,
and `INFLUXDB_ORG` should be the organization that owns that bucket. The URL
defaults to `http://192.168.1.16:8086` and the bucket defaults to `sensordata`;
change those constants if needed. Keep the token private.


