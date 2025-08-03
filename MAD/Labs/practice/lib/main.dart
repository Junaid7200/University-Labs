import 'package:flutter/material.dart';

void main() => runApp(const MyApp());

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    const brandStyle = TextStyle(fontSize: 40, color: Color.fromARGB(255, 12, 179, 17));

    return MaterialApp(
      debugShowCheckedModeBanner: false,
      home: Scaffold(
        appBar: AppBar(
          backgroundColor: const Color.fromARGB(255, 198, 197, 197),
          centerTitle: true,
          title: const Text('GreenThumb', style: brandStyle),
        ),
        body: Padding(
          padding: const EdgeInsets.all(16.0),
          child: Column(
            children: [
              const SizedBox(height: 24),
              const Center(
                child: Text(
                  'Cultivate Your Gardening Skills!',
                  style: TextStyle(fontSize: 34, fontWeight: FontWeight.w600),
                  textAlign: TextAlign.center,
                ),
              ),
              const SizedBox(height: 24),

              SizedBox(
                height: 150,
                child: Row(
                  children: [
                    Expanded(
                      child: Card(
                        color: Colors.orange,
                        child: ListTile(
                          contentPadding: const EdgeInsets.all(12),
                          leading: const Icon(Icons.local_florist, size: 36, color: Colors.green),
                          title: const Text(
                            'Indoor Plants',
                            style: TextStyle(fontSize: 18, fontWeight: FontWeight.w600, color: Colors.white),
                          ),
                        ),
                      ),
                      
                    ),
                    const SizedBox(width: 12),
                    Expanded(
                      child: Card(
                        color: Colors.red,
                        child: ListTile(
                          contentPadding: const EdgeInsets.all(12),
                          leading: const Icon(Icons.water_drop, size: 36, color: Colors.blue),
                          title: const Text(
                            'Vegetables Plants',
                            style: TextStyle(fontSize: 18, fontWeight: FontWeight.w600, color: Colors.white),
                          ),
                        ),
                      ),
                    ),
                    const SizedBox(width: 12),
                    Expanded(
                      child: Card(
                        color: const Color.fromARGB(255, 62, 160, 241),
                        child: ListTile(
                          contentPadding: const EdgeInsets.all(12),
                          leading: const Icon(Icons.sunny, size: 36, color: Colors.orange),
                          title: const Text(
                            'Flower Plants',
                            style: TextStyle(fontSize: 18, fontWeight: FontWeight.w600, color: Colors.white),
                          ),
                        ),
                      ),
                    ),
                  ],
                ),
              ),
              const SizedBox(height: 24),
              SizedBox(
                height: 50,
                child: Row(
                  children: [
                    ClipRRect(
                      borderRadius: BorderRadius.circular(12),
                      child: Image.asset('assets/images/pic1.jpg', height: 250, width: 200, fit: BoxFit.cover),
                    ),
                    SizedBox(width: 500),
                    ClipRRect(
                      borderRadius: BorderRadius.circular(12),
                      child: Image.asset('assets/images/pic1.jpg', height: 250, width: 200, fit: BoxFit.cover),
                    ),
                    SizedBox(width: 500),
                    ClipRRect(
                      borderRadius: BorderRadius.circular(12),
                      child: Image.asset('assets/images/pic1.jpg', height: 250, width: 200, fit: BoxFit.cover),
                    ),
                ],)
              ),
              SizedBox(height: 44),
              //create an elevated button that is centered:
              ElevatedButton(
                onPressed: () {},
                child: const Text(
                  'Start Gardening',
                  style: TextStyle(fontSize: 20, color: Colors.red),
                ),
              ),
            ],

          ),

        ),
      ),
    );
  }
}