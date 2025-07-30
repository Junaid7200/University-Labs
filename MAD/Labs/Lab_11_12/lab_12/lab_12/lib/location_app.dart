import 'package:flutter/material.dart';
import 'package:flutter_spinkit/flutter_spinkit.dart';
import 'package:geolocator/geolocator.dart';
import 'package:http/http.dart' as http;
import 'package:flutter_dotenv/flutter_dotenv.dart';
import 'dart:convert';
import 'weather_app.dart';

class LocationApp extends StatefulWidget {
  const LocationApp({super.key});

  @override
  State<LocationApp> createState() => _LocationAppState();
}

class _LocationAppState extends State<LocationApp> {
  bool _isLoading = false;
  String _city = "Unknown";
  String _temp = "0";

  Future<void> _geolocationPositioning() async {
    print("Getting Location...");
    LocationPermission permission = await Geolocator.checkPermission();
    if (permission == LocationPermission.denied) {
      permission = await Geolocator.requestPermission();
      if (permission == LocationPermission.denied) {
        print('Location permissions are denied');
        return;
      }
    }
    Position position = await Geolocator.getCurrentPosition(
      desiredAccuracy: LocationAccuracy.high,
    );
    print(position.toString());
    print('=========================');
    final apikey = dotenv.env['WEATHERAPI_KEY'];
    final uri = Uri.parse(
      'https://api.weatherapi.com/v1/current.json'
      '?key=$apikey&q=${position.latitude},${position.longitude}&aqi=no');
    final response = await http.get(uri);
    if (response.statusCode == 200) {
      final data = response.body;
      final decoded = json.decode(data);
      final city = "${decoded['location']['name']}, ${decoded['location']['region']}, ${decoded['location']['country']}";
      final temp = "${decoded['current']['temp_c']} °C";
      print("City: $city");
      print("Temperature: $temp");
      setState(() {
        _city = city;
        _temp = temp;
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(centerTitle: true, title: Text("Location App")),
      body: Center(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            ElevatedButton(
              onPressed: () async {
                setState(() {
                  _isLoading = true;
                });
                await _geolocationPositioning();
                setState(() {
                  _isLoading = false;
                });
                Navigator.push(
                  context, 
                  MaterialPageRoute(builder: (context) { return WeatherApp(city: _city, temperature: _temp); }));
              },
              style: ElevatedButton.styleFrom(
                backgroundColor: Color(0xFF2196F3),
                foregroundColor: Colors.white,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(5),
                ),
              ),
              child: Text("Get Location"),
            ),
            if (_isLoading) const SizedBox(height: 20),
            if (_isLoading)
              const SpinKitCircle(color: Color(0xFF2196F3), size: 40),
          ],
        ),
      ),
    );
  }
}
