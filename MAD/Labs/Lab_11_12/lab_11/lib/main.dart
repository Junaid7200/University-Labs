import 'package:flutter/material.dart';
import 'createNote.dart';
import 'savedNotes.dart';

List<String> notes = [];

final ThemeData lightTheme = ThemeData(
  appBarTheme: AppBarTheme(
    backgroundColor: Color(0xFF448AFF),
    foregroundColor: Color(0xFFFFFFFF),
  )
);


void main() {
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      theme: lightTheme,
      home: Home()
    );
  }
}

class Home extends StatelessWidget {
  const Home({super.key});

  @override build(BuildContext context) {
    return Scaffold(
        appBar: AppBar(
          centerTitle: true,
          title: const Text('Notepad')
        ),
        body: Center(
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              SizedBox(
                width: 140,
                child: ElevatedButton(
                  onPressed: () {
                    Navigator.push(
                      context,
                      MaterialPageRoute(builder: (context) {return CreateNote();})
                    );
                  },
                  child: Text('Add Note'),
                ),
              ),
              SizedBox(height: 20,),
              SizedBox(
                width: 140,
                child: ElevatedButton(
                  onPressed: () {
                    Navigator.push(
                      context,
                      MaterialPageRoute(builder: (context) {return DisplayNotes();})
                    );
                  },
                  child: Text('Saved Notes'),
                ),
              )
            ],
          )
        ),
      );
  }
}