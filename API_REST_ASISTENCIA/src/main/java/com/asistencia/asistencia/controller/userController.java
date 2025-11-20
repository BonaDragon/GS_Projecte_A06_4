package com.asistencia.asistencia.controller;

import java.util.List;
import com.asistencia.asistencia.model.*;
import com.asistencia.asistencia.service.*;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
public class userController {

    @Autowired userService userService; 

    @GetMapping("/api/users")
        public ResponseEntity<List<usuari>> readUsers() {
            List<usuari> usuaris = userService.findAllUsers();
            if (usuaris.isEmpty()) {
                return ResponseEntity.status(HttpStatus.OK).body(null);
            }
            return ResponseEntity.status(HttpStatus.OK).body(usuaris);
        }
}
