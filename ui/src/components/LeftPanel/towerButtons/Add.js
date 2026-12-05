import styles from "./towerButtons.module.css";
import plus from "../../../images/plus.svg";

function Add() {
  return (
    <button className={styles.button}>
      <img src={plus} alt="add box icon" />
      <span>Add Box</span>
    </button>
  );
}

export default Add;
