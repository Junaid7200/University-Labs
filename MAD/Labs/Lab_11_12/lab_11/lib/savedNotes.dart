import 'package:flutter/material.dart';
import 'main.dart';

class DisplayNotes extends StatelessWidget {
  const DisplayNotes({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        centerTitle: true,
        title: Text("Saved Notes"),
      ),
      body: Center(
        child: Padding(
          padding: const EdgeInsets.all(8.0),
          child: ListView.builder(
            itemCount: notes.length,
            itemBuilder: (context, index) {
              return Text('${index+1}. ${notes[index]}');
            },),
        ),
      ),
    );
  }
}