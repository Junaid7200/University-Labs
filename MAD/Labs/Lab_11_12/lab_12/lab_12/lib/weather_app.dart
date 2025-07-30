import 'package:flutter/material.dart';




class WeatherApp extends StatelessWidget {
  const WeatherApp({super.key, required this.city, required this.temperature});
  final String city;
  final String temperature;

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text("Weather App"),
      ),
      body: Center(
        child: Text(
          "Current City: $city\nTemperature: $temperature",
          style: TextStyle(fontSize: 24),
        ),
      ),
    );
  }
}