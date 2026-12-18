#include "SparrowCompass.h"


SparrowCompass::SparrowCompass(TwoWire* p_i2c, USBSerial* p_usb)
  :
  i2c(p_i2c),
  usb(p_usb),
  loopcounter(0),
  sensorConfig(p_i2c),
  sensorHub(p_i2c, &sensorConfig)
{}

void SparrowCompass::begin(){
  main_interval_timer = micros();
  blink_interval_timer = micros();
  hw_init();

  sensorHub.begin();
}

void SparrowCompass::work(){

  uint32_t loop_time = micros();
  uint16_t loop_duration = 0;

  // main interval
  if (loop_time - main_interval_timer > MAIN_INTERVAL){
    sensorHub.update();
    handle_usb();
    main_interval_timer = micros();
  }

  // blink interval
  if (loop_time - blink_interval_timer > BLINK_INTERVAL){
    print_frame(sensorHub.getSensorFrame());
    digitalWrite(DEBUG_LED_Pin, !digitalRead(DEBUG_LED_Pin));
    blink_interval_timer = micros();
  }
  loop_duration = micros() - loop_time;
  loopcounter++;
}

void SparrowCompass::init_modules(){

}

void SparrowCompass::hw_init(){
  pinMode(DEBUG_LED_Pin, OUTPUT);
  digitalWrite(DEBUG_LED_Pin, LOW);
  setup_usb();
}

void SparrowCompass::setup_usb(){
  // force USB host to re-enumerate
  pinMode(PA12, OUTPUT);
  digitalWrite(PA12, LOW);
  delay(100);
  digitalWrite(PA12, HIGH);
  HAL_GPIO_DeInit(GPIOA, GPIO_PIN_12);
  usb->begin();
  uint32_t timeout = millis()+10000;
  while(!*usb){
    delay(100);
    if(millis() > timeout) break; // no usb connected
  }
  *usb << hello_world_message;
}
void SparrowCompass::handle_usb(){
  // handle USB input
  if(usb->available()){
    String buffer = usb->readString();
    buffer.replace("\n", "");
    buffer.replace("\r", "");

    // start decoding usb commands
    if(buffer == "deadbeef"){
      switch_to_bootloader();
    }
    else if(buffer == "h" || buffer == "help"){
      *usb << "----------------------------------\n" \
      << " avaliable commands:\n\n" \
      << "help, h\t\t| show this help text.\n" \
      << "deadbeef\t| enter boot mode for DFU.\n" \
      << "mv CC SS HHHH\t| move needle\n" \
      << "\t\t  C: control byte\n" \
      << "\t\t  S: speed byte\n" \
      << "\t\t  H: heading bytes\n" \
      << "stp\t\t| stop needle\n" \
      << "resume\t\t| continue auto needle movement\n" \
      << "plot m/a/g/all\t\t| toggle data plotting\n" \
      << "----------------------------------\n\n";
    }
    else if(buffer.startsWith("mv ") && buffer.length() == 13){
      uint8_t control = strtol(buffer.substring(3,5).c_str(), NULL, 16);
      uint8_t speed = strtol(buffer.substring(6, 8).c_str(), NULL, 16);
      uint16_t heading = strtol(buffer.substring(9).c_str(), NULL, 16);
      *usb << "moving motor to "<< heading <<" with "<< speed <<" rpm.\n";
    }
    else if(buffer == "stp"){
      *usb << "stopped motor\n";
    }
    else if(buffer == "plot m"){
      if(plot_mode & 0x01){
        plot_mode &= 0xFE; // set bit 0 to 0
      }else{
        plot_mode |= 0x01; // set bit 0 to 1
      }
    }
    else if(buffer == "plot a"){
      if(plot_mode & 0x02){
        plot_mode &= 0xFD; // set bit 1 to 0
      }else{
        plot_mode |= 0x02; // set bit 1 to 1
      }
    }
    else if(buffer == "plot g"){
      if(plot_mode & 0x04){
        plot_mode &= 0xFB; // set bit 1 to 0
      }else{
        plot_mode |= 0x04; // set bit 1 to 1
      }
    }
    else if(buffer == "plot all"){
      if(plot_mode){
        plot_mode = 0; // set all bits to 0
      }else{
        plot_mode = 0xFF; // set all bits to 1
      }
    }
    else{ // echo
      *usb << buffer << "\n";
    }
  }
}

void SparrowCompass::switch_to_bootloader(){
  *usb << "switching to bootloader ...\n";
  usb->flush();
	uint32_t* dfu_boot_flag = (uint32_t*)(&_bflag);
	*dfu_boot_flag = DFU_BOOT_FLAG;
	HAL_NVIC_SystemReset();
}

void SparrowCompass::print_frame(SensorFrame* frame){
  *usb << "\n================================================================\n";
  *usb << "Accelerometer (mm/s^2)\t" << frame->acceleration_mm_s2.sample.x << "\t" << frame->acceleration_mm_s2.sample.y << "\t" << frame->acceleration_mm_s2.sample.z << "\t" << (frame->acceleration_mm_s2.valid?"O":"X") << "\n";
  *usb << "Gyroscope (mrad/s)\t"  << frame->angularRate_mrad_s.sample.x << "\t" << frame->angularRate_mrad_s.sample.y << "\t" << frame->angularRate_mrad_s.sample.z << "\t" << (frame->angularRate_mrad_s.valid?"O":"X") << "\n";
  *usb << "Magnetometer (nT)\t" << frame->magneticField_nT.sample.x << "\t" << frame->magneticField_nT.sample.y << "\t" << frame->magneticField_nT.sample.z << "\t" << (frame->magneticField_nT.valid?"O":"X") << "\n";
  *usb << "Location (uDeg)\t\t" << frame->fix.latitude_udeg << "\t" << frame->fix.longitude_udeg << "\t\t" << (frame->fix.valid?"O":"X") << "\n";
  *usb << "================================================================\n";

}