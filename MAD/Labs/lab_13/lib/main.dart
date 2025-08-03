import 'package:flutter/material.dart';
import 'package:flutter/widgets.dart';

void main() {
    runApp(MyApp());
}

class MyApp extends StatelessWidget {
    const MyApp({super.key});

    @override
    Widget build(BuildContext context) {
        return MaterialApp(
            home: Scaffold(
                appBar: AppBar(),
                body: PracticeWidget(),
            )
        );
    }
}

class PracticeWidget extends StatelessWidget {
    const PracticeWidget({super.key});

    Future<void> getLocation() async {
        try {
            await Future.delayed(Duration(seconds: 2));
            print('Location fetched successfully!');
        } catch (e) {
            print('Error fetching location: $e');
        }
    }

    @override
    Widget build(BuildContext context) {
        return Center(
            child: Container(
                width: 200,
                height: 200,
                color: Colors.blue,
                child: Center(
                    child: Column(
                      children: [
                        Text(
                            'Hello, Flutter!',
                            style: TextStyle(
                                color: Colors.white,
                                fontSize: 20,
                            ),
                        ),
                        ElevatedButton(
                          onPressed: getLocation, 
                        child: Text('Get Location'))
                      ],
                    ),
                ),
            ),
        );
    }
}